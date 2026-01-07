# 🧭 Pathfinding Visualizer
**C++ Backend · React (Vite) Frontend · Clean Architecture**

A **web-based pathfinding visualizer** that allows users to interactively explore and compare classic pathfinding algorithms on a 2D grid.  
The project is built with a **high-performance C++ backend** and a **modern React frontend**, following **Clean Architecture principles**.

---

## ✨ Features

- Interactive 2D grid (draw walls, choose start/end)
- Step-by-step visualization of pathfinding algorithms
- Supported algorithms:
  - Breadth-First Search (BFS)
  - Dijkstra’s Algorithm
  - A* (A-Star)
- Real-time animation with adjustable speed
- Algorithm comparison:
  - Number of visited nodes
  - Path length
  - Execution time
- Clean, extensible architecture (easy to add new algorithms)

---

## 🏗️ Architecture Overview

```
[ React Frontend ]
       |
       | REST (JSON)
       v
[ C++ Backend API ]
       |
       v
[ Pathfinding Algorithms ]
```

### Design Principles
- Separation of concerns
- Framework-independent domain logic
- Testable and extensible codebase
- Production-style project structure

---

## 📁 Project Structure

```
pathfinding-visualizer/
├── frontend/                  # React + Vite frontend
│   └── src/
│       ├── app/
│       ├── presentation/
│       ├── application/
│       ├── domain/
│       └── infrastructure/
│
├── backend/                   # C++ backend
│   ├── src/
│   │   ├── api/
│   │   ├── application/
│   │   ├── domain/
│   │   └── infrastructure/
│   ├── include/
│   ├── Makefile
│   └── bin/
│
├── docs/                      # Architecture & design docs
└── README.md
```

---

## ⚙️ Tech Stack

### Frontend
- React
- Vite
- TypeScript
- HTML Canvas

### Backend
- C++17
- Makefile-based build system
- REST API
- Clean Architecture (Domain / Application / Infrastructure)

---

## 🧠 Implemented Algorithms

### Breadth-First Search (BFS)
- Unweighted shortest path
- Level-by-level exploration

### Dijkstra’s Algorithm
- Weighted shortest path
- Priority queue based

### A* (A-Star)
- Heuristic-based (Manhattan distance)
- Faster goal-oriented exploration

All algorithms share a common interface and produce a unified step stream for visualization.

---

## 🚀 Getting Started

### Clone the Repository

```bash
git clone https://github.com/<your-username>/pathfinding-visualizer.git
cd pathfinding-visualizer
```

---

### Build & Run Backend (C++)

```bash
cd backend
make
make run
```

---

### Run Frontend (React)

```bash
cd frontend
npm install
npm run dev
```

Open your browser at:

```
http://localhost:5173
```

---

## 🔌 Backend API

### Endpoint
```
POST /solve
```

### Request Example
```json
{
  "rows": 20,
  "cols": 30,
  "algorithm": "BFS",
  "start": { "row": 0, "col": 0 },
  "end": { "row": 19, "col": 29 },
  "cells": [
    { "row": 5, "col": 6, "type": "WALL" }
  ]
}
```

### Response Example
```json
{
  "valid": true,
  "visitedCount": 124,
  "pathLength": 38,
  "steps": [
    { "type": "visit", "row": 1, "col": 0 },
    { "type": "path", "row": 19, "col": 29 }
  ]
}
```

---

## 🧪 Build Modes (Backend)

```bash
make           # release build
make debug     # debug build
make clean
```

---

## 📌 Roadmap

- Frontend ↔ Backend full integration
- Pause / Resume animation
- Algorithm comparison mode
- Maze generation
- Weighted grids
- Unit tests
- CI pipeline

---

## 📄 License

MIT License
