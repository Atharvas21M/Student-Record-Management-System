# Student Record Management System (C + WebAssembly)

A full-stack Data Structures mini project demonstrating a **Singly Linked List** implemented entirely in **C** and compiled to **WebAssembly (WASM)** via Emscripten, integrated with a clean, interactive web frontend.

---

## 🌟 Overview

In this system, all data structures, memory management, and business logic reside inside **C**. WebAssembly runs the compiled C code in the browser at near-native speed. JavaScript acts strictly as a thin glue layer reading inputs from the DOM, passing data to the WebAssembly module, and rendering results back to the interface.

- **Data Structure**: Singly Linked List
- **Core Logic**: C (`student.c`)
- **Compilation Target**: WebAssembly (`student.wasm` + `student.js` loader)
- **Frontend**: HTML5, CSS3, Vanilla JavaScript glue (`index.html`)

---

## 🚀 Key Features

- **Full CRUD Operations**:
  - **Add Student**: Insert new student records with validation (roll number, name, marks).
  - **Edit Student**: Update student details or change roll numbers with duplicate checking.
  - **Delete Student**: Delete head, middle, or tail records with automatic heap deallocation (`free`).
  - **Search**: Linear search by roll number with instant status reporting.
  - **Clear All**: Reset the entire list with complete memory cleanup.
- **Dynamic Linked List Visualization**: Real-time visual rendering of node linkages (`HEAD → [Roll | Name] → NULL`).
- **Strict Data Validation**:
  - Rejection of duplicate roll numbers.
  - Validation of marks range ($0 \le \text{marks} \le 100$).
  - Required field validation.
- **Zero Memory Leaks**: Proper allocation (`malloc`) and deallocation (`free`) on node insertion, deletion, and list clearing.

---

## 📊 Operations & Time Complexity

| Operation | C Implementation | Time Complexity | Description |
|---|---|:---:|---|
| **Insertion** | `saveStudent()` / `insertSorted()` | $\mathcal{O}(n)$ | Traverses list to locate insertion position. |
| **Deletion by Roll** | `deleteStudent(roll)` | $\mathcal{O}(n)$ | Traverses list to find target node, unlinks it, and calls `free()`. |
| **Searching** | `searchStudent(roll)` / `findNode(roll)` | $\mathcal{O}(n)$ | Linear scan through the linked list. |
| **Traversal / Rendering** | `iterStart()`, `iterAdvance()` | $\mathcal{O}(n)$ | Iterates node-by-node to dynamically render table and diagram. |
| **Reset Form** | `resetForm()` | $\mathcal{O}(1)$ | Resets edit state pointer. |

---

## 📁 Repository Structure

```text
├── index.html       # Web frontend (UI layout, CSS styling, and JS-WASM glue)
├── student.c        # Singly linked list data structure and business logic in C
├── student.js       # Emscripten runtime loader for WebAssembly
├── student.wasm     # Compiled WebAssembly binary
├── build.bat        # Windows build script using Emscripten
├── build.sh         # Unix/macOS build script using Emscripten
├── .gitattributes   # Git line-ending and binary tracking configuration
├── .gitignore       # Git ignore rules for build artifacts and temporary files
├── LICENSE          # MIT Open Source License
└── README.md        # Project documentation
```

---

## ⚡ Quick Start (Running Locally)

Because browsers restrict loading WebAssembly binaries (`.wasm`) over the `file://` protocol due to CORS/security policies, run a lightweight local HTTP server:

### Option 1: Python (Recommended)
```bash
python -m http.server 8000
```
Open your browser and navigate to:
**[http://localhost:8000](http://localhost:8000)**

### Option 2: Node.js (`npx serve`)
```bash
npx serve .
```

---

## 🛠️ Building from Source

To modify `student.c` and recompile to WebAssembly:

### Prerequisites
- Install and activate the **Emscripten SDK (emsdk)**:
  ```bash
  git clone https://github.com/emscripten-core/emsdk.git
  cd emsdk
  ./emsdk install latest
  ./emsdk activate latest
  source ./emsdk_env.sh   # On Windows: emsdk_env.bat
  ```

### Build Command
Run the provided build script:
- **Windows**:
  ```cmd
  build.bat
  ```
- **macOS / Linux**:
  ```bash
  chmod +x build.sh
  ./build.sh
  ```

Or run `emcc` directly:
```bash
emcc student.c -O2 -o student.js \
  -s EXPORTED_RUNTIME_METHODS='["cwrap","ccall","UTF8ToString","stringToUTF8"]' \
  -s EXPORTED_FUNCTIONS='["_malloc","_free"]' \
  -s MODULARIZE=0
```

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

