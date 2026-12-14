# OpenGL Circle Rasterization and Least-Squares Fitting

A C++ graphics programming project using **OpenGL and GLUT** to implement circle rasterization and least-squares best-fit circle fitting on a 20×20 interactive grid.

## 📌 Project Overview

This project contains two graphics programming problems:

- **Problem 1 – Circle Rasterization:** Interactive circle creation using mouse dragging, grid-point selection, and inner/outer boundary visualization.
- **Problem 2 – Least-Squares Circle Fitting:** Interactive point selection and mathematical calculation of a best-fit circle using the least-squares method.

## 📂 Project Structure

```text
OpenGL-Circle-Rasterization/
│
├── Problem-1/
│   ├── Canvas.cpp
│   ├── Canvas.h
│   ├── MyCanvas.cpp
│   ├── MyCanvas.h
│   ├── main.cpp
│   └── Assignment.sln
│
├── Problem-2/
│   ├── Canvas.cpp
│   ├── Canvas.h
│   ├── MyCanvas.cpp
│   ├── MyCanvas.h
│   ├── main.cpp
│   └── Assignment.sln
│
└── README.md
```

## 🟦 Problem 1 – Circle Rasterization

### Features

- Displays a 20×20 grid.
- Creates a circle using mouse dragging.
- Identifies grid points close to the circle.
- Highlights selected points in blue.
- Displays the original circle in blue.
- Displays inner and outer boundary circles in red.

### Controls

| Action | Function |
|---|---|
| Mouse click and drag | Create a circle |
| ESC | Exit application |

## 🔴 Problem 2 – Least-Squares Best-Fit Circle

### Features

- Displays a 20×20 interactive grid.
- Selects and deselects grid points using the mouse.
- Calculates a best-fit circle for selected points.
- Uses algebraic least-squares circle fitting.
- Solves the resulting 3×3 system using Gaussian elimination with partial pivoting.
- Handles insufficient or degenerate point selections.
- Displays the calculated circle in red.

### Controls

| Key / Action | Function |
|---|---|
| Left mouse click | Select or deselect a grid point |
| G | Calculate and display the best-fit circle |
| C | Clear selected points and circle |
| ESC | Exit application |

## 🛠️ Technologies Used

- C++
- OpenGL
- GLUT (OpenGL Utility Toolkit)
- Visual Studio 2022
- Gaussian Elimination
- Least-Squares Method

## ⚙️ Requirements

- Windows operating system
- Visual Studio 2022
- C++ compiler (MSVC)
- OpenGL libraries
- GLUT library (configured in Visual Studio)

## ▶️ How to Run

1. Clone this repository:

   ```bash
   git clone https://github.com/bhavith-30/OpenGL-Circle-Rasterization.git
   ```

2. Open the repository folder.

3. Open the required Visual Studio solution:
   - Problem 1: Open the solution inside `Problem-1`.
   - Problem 2: Open the solution inside `Problem-2`.

4. Select the **Debug** configuration and **Win32** platform.

5. Build the solution using **Build → Build Solution**.

6. Run the application.

## 📐 Mathematical Approach – Problem 2

The circle equation is:

\[
x^2+y^2+Ax+By+C=0
\]

The least-squares method estimates the coefficients \(A\), \(B\), and \(C\) using the selected points.

The center is calculated as:

\[
h=-\frac{A}{2}, \qquad k=-\frac{B}{2}
\]

The radius is:

\[
r=\sqrt{h^2+k^2-C}
\]

The resulting system of three linear equations is solved using Gaussian elimination with partial pivoting.

## 🎯 Learning Outcomes

- Understanding 2D computer graphics.
- Implementing interactive mouse-based drawing.
- Working with OpenGL and GLUT.
- Understanding circle rasterization.
- Applying least-squares curve fitting.
- Implementing Gaussian elimination.
- Handling degenerate mathematical cases.

## 👨‍💻 Author

**Bhavith Kanaparthi**

GitHub: [@bhavith-30](https://github.com/bhavith-30)

## 📜 License

This project is available for educational and learning purposes.
