import { useState, useCallback, useRef } from "react";
import { Grid } from "../../domain/models/Grid";
import { CellType } from "../../domain/models/Cell";
import { Algorithm } from "../../domain/types/Algorithm";
import { createInitialGridState } from "../../application/state/gridStore";
import GridCanvas from "../components/GridCanvas";
import ControlPanel from "../components/ControlPanel";
import { PathfindingApi } from "../../infrastructure/api/pathfindingApi";
import type { SolveRequest } from "../../infrastructure/api/pathfindingApi";

/**
 * Main page for the pathfinding visualizer
 */
function HomePage() {
  const isRunningRef = useRef(false);
  const [version, setVersion] = useState(0);

  const [gridState, setGridState] = useState(() => {
    const state = createInitialGridState();
    // Set default start and end positions
    state.grid.setCellType(0, 0, CellType.START);
    state.grid.setCellType(state.rows - 1, state.cols - 1, CellType.END);
    return state;
  });

  const handleGridChange = useCallback((newGrid: Grid) => {
    setGridState((prev) => ({ ...prev, grid: newGrid }));
  }, []);

  const handleClearGrid = useCallback(() => {
    const newGrid = new Grid(gridState.rows, gridState.cols);
    // Reset start and end to default positions
    newGrid.setCellType(0, 0, CellType.START);
    newGrid.setCellType(gridState.rows - 1, gridState.cols - 1, CellType.END);
    setGridState((prev) => ({
      ...prev,
      grid: newGrid,
      pathfindingState: "idle",
      stats: null,
    }));
  }, [gridState.rows, gridState.cols]);

  const handleResetPathfinding = useCallback(() => {
    const newGrid = new Grid(gridState.rows, gridState.cols);
    // Copy walls, start, and end from current grid
    const currentCells = gridState.grid.getCells();
    const startCell = gridState.grid.getStartCell();
    const endCell = gridState.grid.getEndCell();

    for (let row = 0; row < gridState.rows; row++) {
      for (let col = 0; col < gridState.cols; col++) {
        const cell = currentCells[row][col];
        if (cell.type === CellType.WALL) {
          newGrid.setCellType(row, col, CellType.WALL);
        }
      }
    }

    if (startCell) {
      newGrid.setCellType(startCell.row, startCell.col, CellType.START);
    } else {
      newGrid.setCellType(0, 0, CellType.START);
    }

    if (endCell) {
      newGrid.setCellType(endCell.row, endCell.col, CellType.END);
    } else {
      newGrid.setCellType(gridState.rows - 1, gridState.cols - 1, CellType.END);
    }

    setGridState((prev) => ({
      ...prev,
      grid: newGrid,
      pathfindingState: "idle",
      stats: null,
    }));
  }, [gridState]);

  const handleAlgorithmChange = useCallback((algorithm: Algorithm) => {
    setGridState((prev) => ({ ...prev, selectedAlgorithm: algorithm }));
  }, []);

  const handleSpeedChange = useCallback((speed: number) => {
    setGridState((prev) => ({ ...prev, animationSpeed: speed }));
  }, []);



  const handleStart = useCallback(async () => {
    // Validate grid has start and end
    const startCell = gridState.grid.getStartCell();
    const endCell = gridState.grid.getEndCell();

    if (!startCell || !endCell) {
      alert("Please set both START and END cells before running pathfinding!");
      return;
    }

    // Reset pathfinding first
    gridState.grid.resetPathfinding();
    setVersion(v => v + 1);

    setGridState((prev) => ({
      ...prev,
      pathfindingState: "running",
      stats: null,
    }));

    isRunningRef.current = true;

    try {
      // Create request payload
      const request: SolveRequest = gridState.grid.toJSON() as unknown as SolveRequest;
      request.algorithm = gridState.selectedAlgorithm;

      console.log("Sending request:", request);
      const response = await PathfindingApi.solve(request);
      console.log("Received response:", response);

      if (!response.found && response.steps.length === 0) {
        alert("No path found!");
        setGridState((prev) => ({ ...prev, pathfindingState: "completed" }));
        isRunningRef.current = false;
        return;
      }

      // Animate steps
      const animateSteps = async () => {
        for (let i = 0; i < response.steps.length; i++) {
          if (!isRunningRef.current) break;

          const step = response.steps[i];
          const { row, col, type } = step;

          // Update grid (mutable)
          if (type === "VISITED") {
            gridState.grid.setCellType(row, col, CellType.VISITED);
          } else if (type === "PATH") {
            gridState.grid.setCellType(row, col, CellType.PATH);
          }

          // Trigger re-render by updating version
          setVersion(v => v + 1);

          // Wait
          await new Promise((resolve) => setTimeout(resolve, gridState.animationSpeed));
        }

        if (isRunningRef.current) {
          setGridState((prev) => ({
            ...prev,
            pathfindingState: "completed",
            stats: {
              ...response.stats,
              found: response.found
            }
          }));
          isRunningRef.current = false;
        }
      };

      animateSteps();

    } catch (error) {
      console.error("Pathfinding failed:", error);
      alert("Pathfinding failed. See console for details.");
      setGridState((prev) => ({ ...prev, pathfindingState: "idle" }));
      isRunningRef.current = false;
    }
  }, [gridState]);

  const handleStop = useCallback(() => {
    isRunningRef.current = false;

    if (gridState.pathfindingState === "running") {
      setGridState((prev) => ({
        ...prev,
        pathfindingState: "paused",
      }));
    } else if (gridState.pathfindingState === "paused") {
      // Reset if already paused
      handleResetPathfinding();
    }
  }, [gridState.pathfindingState, handleResetPathfinding]);

  return (
    <div className="home-page">
      <aside className="app-sidebar">
        <header className="app-header">
          <h1>Pathfinding</h1>
          <p className="subtitle">Visualizer</p>
        </header>

        <ControlPanel
          selectedAlgorithm={gridState.selectedAlgorithm}
          animationSpeed={gridState.animationSpeed}
          pathfindingState={gridState.pathfindingState}
          onAlgorithmChange={handleAlgorithmChange}
          onSpeedChange={handleSpeedChange}
          onStart={handleStart}
          onStop={handleStop}
          onClearGrid={handleClearGrid}
          onResetPathfinding={handleResetPathfinding}
        />
      </aside>

      <main className="grid-container">
        <GridCanvas
          grid={gridState.grid}
          cellSize={gridState.cellSize}
          onGridChange={handleGridChange}
          version={version}
        />
      </main>
    </div>
  );
}

export default HomePage;
