// Domain types
export interface Position {
    row: number;
    col: number;
}

export type CellType = 'EMPTY' | 'WALL' | 'START' | 'END' | 'VISITED' | 'PATH' | 'UNKNOWN';

export interface GridCell {
    row: number;
    col: number;
    type: string; // "WALL", "START", "END", etc.
}

export type Algorithm = 'BFS' | 'DIJKSTRA' | 'A_STAR';

// API Request/Response types
export interface SolveRequest {
    rows: number;
    cols: number;
    start: Position;
    end: Position;
    algorithm: Algorithm;
    cells: GridCell[];
}

export interface Step {
    row: number;
    col: number;
    type: CellType;
    timestamp: number;
}

export interface SolveResponse {
    found: boolean;
    stats: {
        nodesVisited: number;
        pathLength: number;
        executionTime: number;
    };
    steps: Step[];
}

const API_URL = import.meta.env.VITE_API_BASE_URL || 'http://localhost:8080';

export class PathfindingApi {
    static async solve(request: SolveRequest): Promise<SolveResponse> {
        try {
            const response = await fetch(`${API_URL}/solve`, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                body: JSON.stringify(request),
            });

            if (!response.ok) {
                throw new Error(`API error: ${response.statusText}`);
            }

            const data = await response.json();
            return data as SolveResponse;
        } catch (error) {
            console.error('Failed to solve pathfinding:', error);
            throw error;
        }
    }
}
