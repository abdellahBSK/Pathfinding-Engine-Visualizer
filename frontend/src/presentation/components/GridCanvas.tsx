import { useRef, useEffect, useState, useCallback } from "react";
import { Grid } from "../../domain/models/Grid";
import { CellType } from "../../domain/models/Cell";

interface GridCanvasProps {
  grid: Grid;
  cellSize: number;
  onGridChange: (grid: Grid) => void;
  version?: number;
}

/**
 * Canvas-based grid renderer with interactive editing
 */
export default function GridCanvas({ grid, cellSize, onGridChange, version = 0 }: GridCanvasProps) {
  const canvasRef = useRef<HTMLCanvasElement>(null);
  const [isDragging, setIsDragging] = useState(false);
  const [dragType, setDragType] = useState<"wall" | "start" | "end" | null>(null);

  /**
   * Get canvas coordinates from mouse event
   */
  const getCellFromEvent = useCallback(
    (e: React.MouseEvent<HTMLCanvasElement> | MouseEvent): { row: number; col: number } | null => {
      const canvas = canvasRef.current;
      if (!canvas) return null;

      const rect = canvas.getBoundingClientRect();
      const x = e.clientX - rect.left;
      const y = e.clientY - rect.top;

      const col = Math.floor(x / cellSize);
      const row = Math.floor(y / cellSize);

      if (grid.isValidPosition(row, col)) {
        return { row, col };
      }
      return null;
    },
    [grid, cellSize]
  );

  /**
   * Draw the grid on canvas
   */
  const drawGrid = useCallback(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;

    const ctx = canvas.getContext("2d");
    if (!ctx) return;

    const rows = grid.getRows();
    const cols = grid.getCols();

    // Clear canvas
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    // Draw cells
    const cells = grid.getCells();
    for (let row = 0; row < rows; row++) {
      for (let col = 0; col < cols; col++) {
        const cell = cells[row][col];
        const x = col * cellSize;
        const y = row * cellSize;

        // Set color based on cell type
        switch (cell.type) {
          case CellType.START:
            ctx.fillStyle = "#22C55E"; // Muted Green
            break;
          case CellType.END:
            ctx.fillStyle = "#EF4444"; // Muted Red
            break;
          case CellType.WALL:
            ctx.fillStyle = "#374151"; // Neutral Dark Gray
            break;
          case CellType.VISITED:
            ctx.fillStyle = "#60A5FA"; // Soft Blue
            break;
          case CellType.PATH:
            ctx.fillStyle = "#F59E0B"; // Warm Amber
            break;
          default:
            ctx.fillStyle = "transparent";
        }

        if (cell.type !== CellType.EMPTY) {
          ctx.fillRect(x, y, cellSize, cellSize);
        }

        // Draw grid lines (Subtle)
        ctx.strokeStyle = "#E5E7EB";
        ctx.lineWidth = 1;
        ctx.strokeRect(x, y, cellSize, cellSize);
      }
    }
  }, [grid, cellSize]);

  /**
   * Handle cell interaction
   */
  const handleCellInteraction = useCallback(
    (e: React.MouseEvent<HTMLCanvasElement> | MouseEvent, type: "wall" | "start" | "end" | null) => {
      const cellPos = getCellFromEvent(e);
      if (!cellPos) return;

      const { row, col } = cellPos;
      const cell = grid.getCell(row, col);
      if (!cell) return;

      // Don't overwrite start when setting end and vice versa
      if (type === "start" && cell.type === CellType.END) return;
      if (type === "end" && cell.type === CellType.START) return;

      // Toggle wall on click, or set start/end
      if (type === "wall") {
        // Don't overwrite start or end with walls
        if (cell.type !== CellType.START && cell.type !== CellType.END) {
          const newType = cell.type === CellType.WALL ? CellType.EMPTY : CellType.WALL;
          grid.setCellType(row, col, newType);
        }
      } else if (type === "start") {
        grid.setCellType(row, col, CellType.START);
      } else if (type === "end") {
        grid.setCellType(row, col, CellType.END);
      }

      onGridChange(grid);
      drawGrid();
    },
    [grid, getCellFromEvent, onGridChange, drawGrid]
  );

  /**
   * Mouse down handler
   */
  const handleMouseDown = useCallback(
    (e: React.MouseEvent<HTMLCanvasElement>) => {
      // Right-click sets end node
      if (e.button === 2 || e.ctrlKey || e.metaKey) {
        e.preventDefault();
        handleCellInteraction(e, "end");
        return;
      }

      const cellPos = getCellFromEvent(e);
      if (!cellPos) return;

      const { row, col } = cellPos;
      const cell = grid.getCell(row, col);
      if (!cell) return;

      // Determine what to do based on current cell
      if (cell.type === CellType.START) {
        setDragType("start");
      } else if (cell.type === CellType.END) {
        setDragType("end");
      } else {
        // Toggle wall on click, or start dragging walls
        setDragType("wall");
        handleCellInteraction(e, "wall");
      }

      setIsDragging(true);
    },
    [grid, getCellFromEvent, handleCellInteraction]
  );

  /**
   * Mouse move handler (for dragging)
   */
  const handleMouseMove = useCallback(
    (e: React.MouseEvent<HTMLCanvasElement> | MouseEvent) => {
      if (!isDragging || !dragType) return;
      handleCellInteraction(e, dragType);
    },
    [isDragging, dragType, handleCellInteraction]
  );

  /**
   * Mouse up handler
   */
  const handleMouseUp = useCallback(() => {
    setIsDragging(false);
    setDragType(null);
  }, []);

  /**
   * Handle mouse leave (stop dragging when mouse leaves canvas)
   */
  const handleMouseLeave = useCallback(() => {
    setIsDragging(false);
    setDragType(null);
  }, []);

  // Redraw when grid changes or version updates
  useEffect(() => {
    drawGrid();
  }, [drawGrid, version]);

  // Set up canvas size
  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;

    const rows = grid.getRows();
    const cols = grid.getCols();
    canvas.width = cols * cellSize;
    canvas.height = rows * cellSize;

    drawGrid();
  }, [grid, cellSize, drawGrid]);

  // Global mouse events for dragging outside canvas
  useEffect(() => {
    if (isDragging) {
      const handleGlobalMouseMove = (e: MouseEvent) => handleMouseMove(e);
      const handleGlobalMouseUp = () => handleMouseUp();

      window.addEventListener("mousemove", handleGlobalMouseMove);
      window.addEventListener("mouseup", handleGlobalMouseUp);

      return () => {
        window.removeEventListener("mousemove", handleGlobalMouseMove);
        window.removeEventListener("mouseup", handleGlobalMouseUp);
      };
    }
  }, [isDragging, handleMouseMove, handleMouseUp]);

  return (
    <div className="grid-canvas-container">
      <canvas
        ref={canvasRef}
        onMouseDown={handleMouseDown}
        onMouseMove={handleMouseMove}
        onMouseUp={handleMouseUp}
        onMouseLeave={handleMouseLeave}
        onContextMenu={(e) => e.preventDefault()}
        style={{
          boxShadow: "0 4px 6px -1px rgba(0, 0, 0, 0.1)",
          borderRadius: "4px",
          backgroundColor: "#ffffff",
          cursor: isDragging ? "grabbing" : "grab",
        }}
      />
    </div>
  );
}

