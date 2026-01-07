import { createCell, CellType } from "./Cell";
import type { Cell } from "./Cell";

/**
 * Grid representing the pathfinding environment
 */
export class Grid {
  private cells: Cell[][];
  private rows: number;
  private cols: number;
  private startCell: Cell | null = null;
  private endCell: Cell | null = null;

  constructor(rows: number, cols: number) {
    this.rows = rows;
    this.cols = cols;
    this.cells = Array.from({ length: rows }, (_, row) =>
      Array.from({ length: cols }, (_, col) => createCell(row, col, CellType.EMPTY))
    );
  }

  /**
   * Get cell at position
   */
  getCell(row: number, col: number): Cell | null {
    if (this.isValidPosition(row, col)) {
      return this.cells[row][col];
    }
    return null;
  }

  /**
   * Set cell type at position
   */
  setCellType(row: number, col: number, type: CellType): void {
    if (!this.isValidPosition(row, col)) return;

    const cell = this.cells[row][col];
    
    // Handle special cell types
    if (type === CellType.START) {
      // Remove old start cell
      if (this.startCell) {
        this.startCell.type = CellType.EMPTY;
      }
      this.startCell = cell;
    } else if (type === CellType.END) {
      // Remove old end cell
      if (this.endCell) {
        this.endCell.type = CellType.EMPTY;
      }
      this.endCell = cell;
    } else {
      // Clear special cells if overwriting
      if (cell === this.startCell) {
        this.startCell = null;
      }
      if (cell === this.endCell) {
        this.endCell = null;
      }
    }

    cell.type = type;
  }

  /**
   * Check if position is valid
   */
  isValidPosition(row: number, col: number): boolean {
    return row >= 0 && row < this.rows && col >= 0 && col < this.cols;
  }

  /**
   * Get all cells as 2D array
   */
  getCells(): Cell[][] {
    return this.cells;
  }

  /**
   * Get start cell
   */
  getStartCell(): Cell | null {
    return this.startCell;
  }

  /**
   * Get end cell
   */
  getEndCell(): Cell | null {
    return this.endCell;
  }

  /**
   * Reset grid to empty state (keep walls)
   */
  resetPathfinding(): void {
    for (let row = 0; row < this.rows; row++) {
      for (let col = 0; col < this.cols; col++) {
        const cell = this.cells[row][col];
        if (cell.type === CellType.VISITED || cell.type === CellType.PATH) {
          cell.type = CellType.EMPTY;
        }
      }
    }
  }

  /**
   * Clear entire grid
   */
  clear(): void {
    this.startCell = null;
    this.endCell = null;
    for (let row = 0; row < this.rows; row++) {
      for (let col = 0; col < this.cols; col++) {
        this.cells[row][col] = createCell(row, col, CellType.EMPTY);
      }
    }
  }

  /**
   * Get dimensions
   */
  getRows(): number {
    return this.rows;
  }

  getCols(): number {
    return this.cols;
  }

  /**
   * Convert grid to JSON format for backend
   */
  toJSON(): {
    rows: number;
    cols: number;
    cells: { row: number; col: number; type: string }[];
    start: { row: number; col: number } | null;
    end: { row: number; col: number } | null;
  } {
    const cells = this.cells.flat().filter(cell => cell.type === CellType.WALL);
    return {
      rows: this.rows,
      cols: this.cols,
      cells: cells.map(cell => ({ row: cell.row, col: cell.col, type: cell.type })),
      start: this.startCell ? { row: this.startCell.row, col: this.startCell.col } : null,
      end: this.endCell ? { row: this.endCell.row, col: this.endCell.col } : null,
    };
  }
}

