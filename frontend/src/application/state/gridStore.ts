import { Grid } from "../../domain/models/Grid";
import { Algorithm } from "../../domain/types/Algorithm";

/**
 * Pathfinding execution state
 */
export type PathfindingState = "idle" | "running" | "paused" | "completed";

/**
 * Grid state store
 * Phase 3: Enhanced state management with algorithm selection and animation controls
 */
export interface GridState {
  grid: Grid;
  rows: number;
  cols: number;
  cellSize: number;
  isDragging: boolean;
  dragType: "wall" | null;
  
  // Pathfinding state
  selectedAlgorithm: Algorithm;
  animationSpeed: number; // milliseconds per step (lower = faster)
  pathfindingState: PathfindingState;
  
  // Stats (updated after pathfinding completes)
  stats: {
    nodesVisited: number;
    pathLength: number;
    executionTime: number;
    found: boolean;
  } | null;
}

/**
 * Default grid configuration
 */
export const DEFAULT_ROWS = 20;
export const DEFAULT_COLS = 30;
export const DEFAULT_CELL_SIZE = 25;
export const DEFAULT_ANIMATION_SPEED = 10; // milliseconds per step
export const MIN_ANIMATION_SPEED = 1;
export const MAX_ANIMATION_SPEED = 100;

/**
 * Create initial grid state
 */
export function createInitialGridState(): GridState {
  return {
    grid: new Grid(DEFAULT_ROWS, DEFAULT_COLS),
    rows: DEFAULT_ROWS,
    cols: DEFAULT_COLS,
    cellSize: DEFAULT_CELL_SIZE,
    isDragging: false,
    dragType: null,
    selectedAlgorithm: Algorithm.BFS,
    animationSpeed: DEFAULT_ANIMATION_SPEED,
    pathfindingState: "idle",
    stats: null,
  };
}

