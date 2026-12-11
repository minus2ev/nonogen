# Image to Nonogram Generator

An end-to-end C++ tool for processing images, generating solvable Nonogram (Picross) puzzles, and providing an interactive deduction/solving interface.

## Overview

This project is an attempt to convert input images into verified, solvable Nonogram puzzles. It features a bidirectional Dynamic Programming deduction engine to validate single-line constraints, a 2D puzzle generation pipeline, and an interactive UI for playing and solving the generated boards.

## Features

* [done] **Bidirectional DP Solver:** Core deduction engine utilizing forward and backward DP passes to compute valid cell states.
  * Multi-threaded solver is available in [mt_solver](https://github.com/minus2ev/nonogen/tree/mt_solver) branch, but due to exponential growth of data cross-over between lines being solved it doesn't demonstrate higher performance than single-threaded.
* [in progress] **Image Processing & Puzzle Generation:** Loads images, downsamples them to a defined puzzle dimension, binarizes them, and generates row and column clues.
* [todo] **Interactive UI:** Solve, view, and interact with generated Nonograms directly.

### Development Tools

* C++17 compatible compiler
* CMake (3.15+)
* Qt6 (Gui and Widgets components)
* [Catch2](https://github.com/catchorg/Catch2), fetched via CMake

### How It Works

* **Image Preprocessing**: 
  * Grayscales, resizes, and threshold-binarizes an image into a black-and-white grid.
  * Provides tools to alter image processing and binarization criteria to ensure solvable puzzle.
* **Solvability Check (DP Engine)**:
  * Computes forward and backward DP passes across all rows and columns.
  * Evaluates cell intersection via can_be_filled() and can_be_empty().
  * Verifies if the board can be logically resolved without blind guessing.
* **Interactive Play**: Renders the verified board into the UI for user solving.

### Contributing

Contributions, issues, and feature requests are welcome!

### License

Distributed under the MIT License.