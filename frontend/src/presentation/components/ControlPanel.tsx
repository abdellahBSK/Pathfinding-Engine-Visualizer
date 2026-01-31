import { Algorithm } from "../../domain/types/Algorithm";
import {
  MIN_ANIMATION_SPEED,
  MAX_ANIMATION_SPEED,
} from "../../application/state/gridStore";
import type { PathfindingState } from "../../application/state/gridStore";

interface ControlPanelProps {
  selectedAlgorithm: Algorithm;
  animationSpeed: number;
  pathfindingState: PathfindingState;
  onAlgorithmChange: (algorithm: Algorithm) => void;
  onSpeedChange: (speed: number) => void;
  onStart: () => void;
  onStop: () => void;
  onClearGrid: () => void;
  onResetPathfinding: () => void;
}

/**
 * Control panel for grid operations and pathfinding
 * Phase 3: Full UI controls with algorithm selector, speed slider, and start/stop
 */
export default function ControlPanel({
  selectedAlgorithm,
  animationSpeed,
  pathfindingState,
  onAlgorithmChange,
  onSpeedChange,
  onStart,
  onStop,
  onClearGrid,
  onResetPathfinding,
}: ControlPanelProps) {
  const isRunning = pathfindingState === "running";

  return (
    <div className="control-panel">
      <div className="controls-section">
        <div className="control-group">
          <label htmlFor="algorithm-select" className="control-label">
            Algorithm:
          </label>
          <select
            id="algorithm-select"
            className="control-select"
            value={selectedAlgorithm}
            onChange={(e) => onAlgorithmChange(e.target.value as Algorithm)}
            disabled={isRunning}
          >
            <option value={Algorithm.BFS}>BFS (Breadth-First Search)</option>
            <option value={Algorithm.DIJKSTRA}>Dijkstra</option>
            <option value={Algorithm.A_STAR}>A* (A-Star)</option>
          </select>
        </div>

        <div className="control-group">
          <label htmlFor="speed-slider" className="control-label">
            Speed: {animationSpeed}ms/step
          </label>
          <input
            id="speed-slider"
            type="range"
            min={MIN_ANIMATION_SPEED}
            max={MAX_ANIMATION_SPEED}
            value={animationSpeed}
            onChange={(e) => onSpeedChange(Number(e.target.value))}
            disabled={isRunning}
            className="control-slider"
          />
          <div className="speed-labels">
            <span>Fast</span>
            <span>Slow</span>
          </div>
        </div>
      </div>

      <div className="controls-row">
        <button
          onClick={onStart}
          disabled={isRunning || pathfindingState === "completed"}
          className="control-button control-button-primary"
        >
          {pathfindingState === "paused" ? "Resume" : "Start"}
        </button>
        <button
          onClick={onStop}
          disabled={!isRunning && pathfindingState !== "paused"}
          className="control-button control-button-secondary"
        >
          {pathfindingState === "paused" ? "Reset" : "Stop"}
        </button>
        <button onClick={onResetPathfinding} className="control-button control-button-secondary">
          Reset Pathfinding
        </button>
        <button onClick={onClearGrid} className="control-button control-button-secondary">
          Clear Grid
        </button>
      </div>

      <div className="instructions">
        <p>
          <strong>Instructions:</strong>
        </p>
        <ul>
          <li>
            Click on a cell to set <span style={{ color: "#22C55E", fontWeight: 600 }}>START</span> (Green)
          </li>
          <li>
            Right-click (or hold Ctrl/Cmd) to set <span style={{ color: "#EF4444", fontWeight: 600 }}>END</span> (Red)
          </li>
          <li>
            Click and drag to draw/erase <span style={{ color: "#374151", fontWeight: 600 }}>WALLS</span> (Gray)
          </li>
          <li>Click on START/END and drag to move them</li>
          <li>Select an algorithm and click "Start" to visualize pathfinding</li>
        </ul>
      </div>
    </div>
  );
}
