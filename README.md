# Image to Nonogram Generator

An end-to-end C++ tool for processing images, generating solvable Nonogram (Picross) puzzles, and providing an interactive deduction/solving interface.

## Overview

This project is an attempt to convert input images into verified, solvable Nonogram puzzles. It will feature a bidirectional Dynamic Programming deduction engine to validate single-line constraints, a 2D puzzle generation pipeline, and an interactive UI for playing and solving the generated boards.

## Features

* [done] **Bidirectional DP Solver:** Core deduction engine utilizing forward and backward DP passes to compute valid cell states.
  * Multi-threaded solver is available in [mt_solver](https://github.com/minus2ev/nonogen/tree/mt_solver) branch, but due to high solve path linearity it's less effective than single-threaded.
* [todo] **Image Processing & Generation:** Downsamples images and converts pixel density into clues to construct Nonogram layouts.
* [todo] **Solvability Validation:** Ensures generated puzzles contain logical pathways before presentation.
* [todo] **Interactive UI:** Solve, view, and interact with generated Nonograms directly.

### Development Tools

* C++17 compatible compiler
* CMake (3.15+)
* [Catch2](https://github.com/catchorg/Catch2), fetched via CMake

### How It Works

* **Image Preprocessing**: Grayscales, resizes, and threshold-binarizes an image into a black-and-white grid.
* **Solvability Check (DP Engine)**:
  * Computes forward and backward DP passes across all rows and columns.
  * Evaluates cell intersection via can_be_filled() and can_be_empty().
  * Verifies if the board can be logically resolved without blind guessing.
* **Interactive Play**: Renders the verified board into the UI for user solving.

### Contributing

Contributions, issues, and feature requests are welcome!

### License

Distributed under the MIT License.