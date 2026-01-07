/**
 * Cell state in the grid
 */
export const CellType = {
  EMPTY: "EMPTY",
  WALL: "WALL",
  START: "START",
  END: "END",
  VISITED: "VISITED",
  PATH: "PATH",
} as const;

export type CellType = (typeof CellType)[keyof typeof CellType];

/**
 * Cell position and type
 */
export interface Cell {
  row: number;
  col: number;
  type: CellType;
}

/**
 * Create an empty cell at the given position
 */
export function createCell(row: number, col: number, type: CellType = CellType.EMPTY): Cell {
  return { row, col, type };
}

