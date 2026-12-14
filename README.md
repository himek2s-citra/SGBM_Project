# Semi-Global Block Matching (SGBM)

## Project Description

This project implements a stereo image matching algorithm using OpenCV's StereoSGBM (Semi-Global Block Matching).

The program processes a pair of stereo images, calculates a disparity map and measures the computation time. It also saves the raw disparity data and a normalized visualization of the result.

## Technologies

- C++
- OpenCV
- CMake
- GCC
- Visual Studio Code

## Project Structure

```text
SGBM_Project/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── src/
│   └── main.cpp
├── data/
│   ├── aloeL.jpg
│   └── aloeR.jpg
├── results/
│   ├── disparity_bs*.png
│   ├── disparity_nd*.png
│   ├── disparity_mode_*.png
│   └── raw disparity data
└── build/  (local build directory, not tracked by Git)
```

## Input Data

The project uses a stereo image pair:

- `aloeL.jpg` – left image
- `aloeR.jpg` – right image

The images are taken from the OpenCV sample dataset.

## Algorithm

The program performs the following operations:

1. Loading the left and right stereo images.
2. Checking image dimensions.
3. Converting images to grayscale.
4. Initializing the StereoSGBM algorithm.
5. Calculating the disparity map.
6. Measuring computation time.
7. Saving raw disparity data.
8. Creating and saving a normalized disparity visualization.
9. Calculating the percentage of valid disparity pixels.

## Configuration

The main experimental parameters include:

| Parameter | Value |
|---|---:|
| minDisparity | 0 |
| numDisparities | 128 |
| blockSize | 7 |
| P1 | 392 |
| P2 | 1568 |
| disp12MaxDiff | 1 |
| preFilterCap | 31 |
| uniquenessRatio | 10 |
| speckleWindowSize | 100 |
| speckleRange | 2 |
| Algorithm mode (current configuration) | MODE_HH |
| Number of measurements | 5 |
| Warm-up computations | 1 |
| Image resolution | 1282 × 1110 |

The algorithm mode and selected parameters can be changed in `src/main.cpp` to perform experiments.
## Experiments

Three experiments were performed to investigate the influence of selected StereoSGBM parameters.

### Experiment 1 – Block Size

| blockSize | Average time (ms) | Valid pixels (%) |
|---:|---:|---:|
| 3 | 80.62 | 78.13 |
| 5 | 91.55 | 78.43 |
| 7 | 103.40 | 78.97 |
| 9 | 98.98 | 79.26 |

### Experiment 2 – Number of Disparities

| numDisparities | Average time (ms) | Valid pixels (%) |
|---:|---:|---:|
| 64 | 61.72 | 63.91 |
| 96 | 71.75 | 70.76 |
| 128 | 89.76 | 78.97 |
| 160 | 119.56 | 77.49 |

### Experiment 3 – SGBM Modes

The following algorithm modes were compared:

| Mode | Average time (ms) | Valid pixels (%) |
|---|---:|---:|
| MODE_SGBM | 329.99 | 78.84 |
| MODE_SGBM_3WAY | 97.65 | 78.97 |
| MODE_HH | 713.73 | 78.58 |

## Results and Conclusions

The experiments demonstrated that the selected StereoSGBM parameters influence both computation time and the resulting disparity maps.

The `blockSize = 9` configuration achieved the highest percentage of valid pixels in the first experiment.

The `numDisparities = 128` configuration achieved the highest percentage of valid pixels in the second experiment.

Among the tested algorithm modes, `MODE_SGBM_3WAY` achieved the shortest computation time and the highest percentage of valid pixels.

The results show a trade-off between computational performance and disparity map characteristics.

## Build and Run

Requirements:

- C++ compiler (GCC)
- CMake
- OpenCV

Build the project:

```bash
cmake -S . -B build
cmake --build build
```

Run the application from the project root directory:

```bash
./build/sgbm_app.exe
```

## Output

The program saves the results in the `results/` directory:

- Disparity visualization (`.png`)
- Raw disparity data (`.yml`)
- Computation time and valid pixel statistics displayed in the terminal.

## Author

Individual C++ project – IGP 2026.
