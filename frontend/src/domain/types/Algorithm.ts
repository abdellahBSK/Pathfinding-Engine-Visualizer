/**
 * Pathfinding algorithm types
 */
export const Algorithm = {
  BFS: "BFS",
  DIJKSTRA: "DIJKSTRA",
  A_STAR: "A_STAR",
} as const;

export type Algorithm = (typeof Algorithm)[keyof typeof Algorithm];

