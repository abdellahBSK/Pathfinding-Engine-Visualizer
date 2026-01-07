import { CellType } from "./Cell";

/**
 * A single step in the pathfinding algorithm execution
 */
export interface Step {
  row: number;
  col: number;
  type: CellType; // VISITED or PATH
  timestamp: number; // Relative time in the animation sequence
}

/**
 * Algorithm execution result
 */
export interface PathfindingResult {
  steps: Step[];
  stats: {
    nodesVisited: number;
    pathLength: number;
    executionTime: number; // in milliseconds
  };
  found: boolean; // Whether a path was found
}

