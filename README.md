# 📊 Sorting Visualizer & Big Data Performance Benchmark in C (SDL2)

This project, written in **C** using the **SDL2** graphics library, visually demonstrates and benchmarks the execution time and computational complexity of various sorting algorithms on large datasets (*Big Data*). It bridges the gap between theoretical time complexity (Big O notation) and real-world runtime performance through real-time graphical visualization.

---

## 🎯 Project Objectives
* **Visualize Sorting Evolution:** Render real-time graphical representations of how different algorithms sort arrays using **SDL2**.
* **Benchmark Big Data Performance:** Accurately measure execution times across large dataset sizes (N) using `<time.h>` or `SDL_GetTicks()`.
* **Analyze Algorithmic Complexity:** Compare theoretical asymptotic complexity (O(n²) vs. O(n \log n)) against empirical runtime speed.

---

## ⚙️ Implemented Algorithms

| Algorithm          | Best Case  | Average Case | Worst Case | Space Complexity |
|--------------------|------------|--------------|------------|------------------| 
| **Bubble Sort**    |    O(n)    |     O(n²)    |    O(n²)   |        O(1)      |
| **Insertion Sort** |    O(n)    |     O(n²)    |    O(n²)   |        O(1)      |
| **Merge Sort**     | O(n\log n) |  O(n\log n)  | O(n\log n) |        O(n)      |
| **Quick Sort**     | O(n\log n) |  O(n\log n)  |    O(n²)   |      O(log n)    |

*(Note: Update this table to match the exact sorting algorithms inside your `sort/` folder).*

---

## 🚀 Getting Started

### Prerequisites
* A C compiler (e.g., **GCC**)
* **SDL2** development library

#### Installing SDL2:
* **Ubuntu / Debian:**
  ```bash
  sudo apt-get update && sudo apt-get install libsdl2-dev
  ```
* **macOS (via Homebrew):**
  ```bash
  brew install sdl2
  ```
* **Windows (MinGW / MSYS2):**
  ```bash
  pacman -S mingw-w64-x86_64-SDL2
  ```

### Compilation & Execution
1. **Clone the repository:**
   ```bash
   git clone https://github.com/Ngoabap/sorting-visualizer-in-C-with-SDL2.git
   cd sorting-visualizer-in-C-with-SDL2/sort
   ```

2. **Compile the program:**
   *(Adjust `*.c` if you have a specific main file name)*
   ```bash
   gcc *.c -o sorting_view -lSDL2 -Wall -O2
   ```

3. **Run the visualizer:**
   ```bash
   ./sorting_view
   ```

---

## 📁 Project Structure
```text
sorting-visualizer-in-C-with-SDL2/
├── sort/               # C source files (.c) and headers (.h)
└── README.md           # Project documentation
```

---

## 💡 Key Takeaways
Combining **SDL2** visualization with execution bench marking highlights how rapidly quadratic O(n^2) algorithms slow down as data scales up, proving why O(n \log n) divide-and-conquer algorithms are essential for *Big Data* processing.

---

## 👤 Author
* **Ngoabap Rayan** – Computer Science Student
* GitHub: https://github.com/Ngoabap
