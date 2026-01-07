import { useState, useCallback } from "react";
import { Grid } from "../../domain/models/Grid";
import { CellType } from "../../domain/models/Cell";
import { Algorithm } from "../../domain/types/Algorithm";
import { createInitialGridState } from "../../application/state/gridStore";
import GridCanvas from "../components/GridCanvas";
import ControlPanel from "../components/ControlPanel";

/**
 * Main page for the pathfinding visualizer
 */
function HomePage() {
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

  const handleStart = useCallback(() => {
    // Validate grid has start and end
    const startCell = gridState.grid.getStartCell();
    const endCell = gridState.grid.getEndCell();

    if (!startCell || !endCell) {
      alert("Please set both START and END cells before running pathfinding!");
      return;
    }

    // Reset pathfinding first
    gridState.grid.resetPathfinding();

    // In Phase 3, we just set the state. Actual pathfinding will be in Phase 7-8
    setGridState((prev) => ({
      ...prev,
      pathfindingState: "running",
      stats: null,
    }));

    // TODO: Phase 7-8 will implement actual pathfinding logic
    console.log("Starting pathfinding with algorithm:", gridState.selectedAlgorithm);
    console.log("Animation speed:", gridState.animationSpeed, "ms/step");
  }, [gridState]);

  const handleStop = useCallback(() => {
    if (gridState.pathfindingState === "paused") {
      // Reset if already paused
      handleResetPathfinding();
    } else {
      // Pause if running
      setGridState((prev) => ({
        ...prev,
        pathfindingState: "paused",
      }));
    }
  }, [gridState.pathfindingState, handleResetPathfinding]);

  return (
    <div className="home-page">
      <header className="app-header">
        <h1>Pathfinding Visualizer</h1>
        <p className="subtitle">Visualize BFS, Dijkstra, and A* algorithms</p>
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

      <div className="grid-container">
        <GridCanvas
          grid={gridState.grid}
          cellSize={gridState.cellSize}
          onGridChange={handleGridChange}
        />
      </div>
    </div>
  );
}

export default HomePage;
