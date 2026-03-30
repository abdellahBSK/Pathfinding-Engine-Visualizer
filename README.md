# 🧭 Pathfinding Visualizer
**Native C++ Backend · React (Vite) Frontend · Custom HTTP Bridge**

A **high-performance pathfinding visualizer** that demonstrates how to connect a modern web interface with a raw native backend. 
This project allows users to interactively explore and compare classic pathfinding algorithms (BFS, Dijkstra, A*) on a 2D grid, with the heavy lifting done by C++.

---

## ✨ Features

- **Interactive Grid**: Draw walls, move start/end nodes, and clear the board.
- **Native Performance**: Algorithms run in optimized C++17.
- **Real-Time Visualization**: Smooth 60fps animation of the search process and final path.
- **Algorithm Comparison**:
  - **BFS**: Guarantess shortest path in unweighted graphs.
  - **Dijkstra**: Uses priority queues for optimal pathfinding.
  - **A* (A-Star)**: Uses Manhattan distance heuristic for fastest performance.
- **Detailed Stats**: View execution time, nodes visited, and path length.

---

## 🏗️ Architecture & Communication

This project demonstrates a **"Native Backend, Web Frontend"** architecture. Instead of using a heavy framework like Crow or Drogon, the backend implements a **custom, lightweight HTTP server** from scratch to handle communication.

### The communication flow is as follows:

1.  **Frontend (React/TypeScript)**:
    -   Manages the Grid state and UI logic.
    -   Converts the Grid object into a JSON payload.
    -   Sends a `POST` request to `http://localhost:8080/solve` using the browser's `fetch` API.

2.  **Network Layer (JSON over HTTP)**:
    -   Data is exchanged in strictly typed JSON format.
    -   **Request**: Contains grid dimensions, wall positions, start/end coordinates, and selected algorithm.
    -   **Response**: Contains a list of "steps" (visited nodes) and the final path sequence.

3.  **Backend (C++17)**:
    -   **Server**: A raw socket-based `HttpServer` listens on port 8080.
    -   **Parsing**: Uses `nlohmann/json` to parse the incoming JSON string into C++ structs (`SolveRequest`).
    -   **Domain**: runs the selected algorithm (BFS, Dijkstra, or A*) on the internal `Grid` model.
    -   **Response**: The steps are recorded, serialized back to JSON, and sent successfully.

```mermaid
sequenceDiagram
    participant UI as React Frontend
    participant API as C++ HTTP Server
    participant Algo as Pathfinding Logic

    UI->>UI: User clicks "Start"
    UI->>API: POST /solve (JSON)
    Note right of UI: { algorithm: "BFS", grid: [...] }
    
    API->>Algo: Run Algorithm
    Algo->>Algo: Compute Path & Steps
    Algo-->>API: Return Result
    
    API-->>UI: 200 OK (JSON)
    Note left of API: { steps: [...], stats: {...} }
    
    UI->>UI: Animate Steps on Canvas
```

---

## 📁 Project Structure

```bash
pathfinding-visualizer/
├── frontend/                  # React + Vite + TypeScript
│   ├── src/
│   │   ├── presentation/      # UI Components (Pages, Canvas, Controls)
│   │   ├── application/       # State Management
│   │   ├── domain/            # Frontend Models (Grid, Cell)
│   │   └── infrastructure/    # API Client (fetch wrapper)
│
├── backend/                   # C++17 Native Application
│   ├── src/
│   │   ├── api/               # Request/Response Parsing
│   │   ├── application/       # Service Layer to orchestrate algorithms
│   │   ├── domain/            # Core Business Logic (Grid, Position)
│   │   ├── infrastructure/    # Algorithms (BFS, A*, Dijkstra) & HTTP Server
│   ├── Makefile               # Build System
│   └── bin/                   # Compiled Executables
```

---

## 🚀 Getting Started

### 🐳 Using Docker (Recommended)

The easiest way to run the entire application (Frontend and Backend) is using Docker Compose.

```bash
docker compose build
docker compose up -d
```
- **Frontend**: Available at `http://localhost:5173`
- **Backend API**: Listening on `http://localhost:8080`

### 💻 Manual Setup

#### Prerequisites
- **C++ Compiler**: GCC or Clang (supporting C++17)
- **Node.js**: v16+ (for frontend)
- **Make**: For building the backend

### 1. Build and Run Backend

The backend listens on port `8080`.

```bash
cd backend
make clean
make        # Compile optimized release build
make run    # Start the server
```
*You should see `Server listening on port 8080`. The terminal will also log incoming requests and algorithm stats.*

### 2. Run Frontend

The frontend runs on port `5173`.

```bash
cd frontend
npm install
npm run dev
```
*Open your browser at `http://localhost:5173`.*

---

## 🔌 API Contract

### `POST /solve`

**Request Body:**
```json
{
  "rows": 20,
  "cols": 30,
  "algorithm": "A_STAR",
  "start": { "row": 0, "col": 0 },
  "end": { "row": 19, "col": 29 },
  "cells": [
    { "row": 5, "col": 6, "type": "WALL" },
    { "row": 5, "col": 7, "type": "WALL" }
  ] // Optimized: only sends non-empty cells
}
```

**Response Body:**
```json
{
  "found": true,
  "stats": {
      "nodesVisited": 45,
      "pathLength": 32,
      "executionTime": 0.5
  },
  "steps": [
    { "type": "VISITED", "row": 0, "col": 1 },
    { "type": "VISITED", "row": 1, "col": 0 },
    "...",
    { "type": "PATH", "row": 19, "col": 29 }
  ]
}
```

---

## 🛠️ Tech Stack

### Frontend
- **React 18**: Component-based UI.
- **Vite**: Ultra-fast build tool.
- **TypeScript**: Type safety for API contracts.
- **HTML5 Canvas**: High-performance grid rendering.

### Backend
- **C++17**: Core logic.
- **nlohmann/json**: Modern JSON library for C++.
- **POSIX Sockets**: Custom networking layer.
- **Standard Library**: Used extensively (`std::vector`, `std::priority_queue`, `std::unique_ptr`).

---

## 📌 Roadmap & Status

- [x] **Backend**: Core algorithms (BFS, Dijkstra, A*) implemented.
- [x] **Backend**: JSON parsing and response building.
- [x] **Frontend**: Interactive Grid and Controls.
- [x] **Integration**: Full end-to-end communication.
- [x] **Visualization**: Smooth animation and real-time redrawing.
- [ ] **Advanced Algorithms**: Bidirectional search, Greedy Best-First.
- [ ] **Maze Generation**: Recursive backtracking maze generator.

---

## 📄 License

MIT License
