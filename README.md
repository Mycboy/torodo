# Task 2: Rice Grading from a Tray Image

## Files

- [`main.cpp`](main.cpp) — C++ program that reads `starter/data/expected/RS-1041_objects.csv` line by line into `GrainObject` structs, counts object classes with `std::map`, computes the broken percentage, and reports whole-grain length statistics.
- [`result.txt`](result.txt) — Printed output produced by running the program on `starter/data/expected/RS-1041_objects.csv`.
- [`previews/RS-1041.jpg`](previews/RS-1041.jpg) — Preview image of tray `RS-1041`.

## How to Compile and Run

Compile from the repository root with `g++`:

```bash
g++ -std=c++14 -O2 -Wall -Wextra main.cpp -o rice_grader
```

Start the program (Linux/macOS):

```bash
./rice_grader
```

On Windows (MinGW `g++`):

```powershell
g++ -std=c++14 -O2 -Wall -Wextra main.cpp -o rice_grader.exe
.\rice_grader.exe
```

You can optionally pass a custom CSV file path as the first argument (`./rice_grader path/to/objects.csv`).

## Printed Result

```text
Total objects: 125
Class counts:
  broken: 21
  cluster: 3
  discoloured: 6
  dust: 8
  edge: 5
  foreign: 2
  whole: 80
Broken percentage: 20.8%
Whole grain length (mm):
  Shortest: 5.29
  Longest:  6.53
  Average:  5.85
```

## Explanation

To compile the program with `g++`, run `g++ -std=c++14 -O2 -Wall -Wextra main.cpp -o rice_grader` in the repository root directory. You can then start it by running `./rice_grader` (or `.\rice_grader.exe` on Windows), which reads `starter/data/expected/RS-1041_objects.csv` by default, or pass a different CSV path as a command-line argument. The program stores each detected object's length, width, and class in a `GrainObject` struct, counts each class with a `std::map`, and computes the broken percentage and whole-grain length statistics. Based on the output and `previews/RS-1041.jpg`, this rice sample is not good quality. It has a high broken rate of 20.8% (21 broken grains out of 101 whole plus broken grains) along with 6 discoloured grains, which lowers both cooking quality and market value. More importantly, the tray contains 2 foreign objects (visible as a dark stone-like piece and an unhusked/foreign object in the top half of the photo) and 8 dust particles, meaning the rice would require further cleaning and sorting before sale.
