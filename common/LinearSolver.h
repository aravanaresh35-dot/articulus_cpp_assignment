// Gaussian elimination with partial pivoting for small dense systems.
#ifndef LINEAR_SOLVER_H
#define LINEAR_SOLVER_H
#include <algorithm>
#include <cmath>

// Solves a * x = b. Returns false if the matrix is numerically singular.
template <int N>
bool solveLinearSystem(double a[N][N], double b[N], double x[N]) {
    const double kRelativeTolerance = 1e-12;
    double largest = 0.0;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c) largest = std::max(largest, std::fabs(a[r][c]));

    for (int col = 0; col < N; ++col) {
        int pivot = col;
        for (int r = col + 1; r < N; ++r)
            if (std::fabs(a[r][col]) > std::fabs(a[pivot][col])) pivot = r;
        if (std::fabs(a[pivot][col]) <= kRelativeTolerance * largest) return false;
        if (pivot != col) {
            for (int c = 0; c < N; ++c) std::swap(a[pivot][c], a[col][c]);
            std::swap(b[pivot], b[col]);
        }
        for (int r = col + 1; r < N; ++r) {
            const double factor = a[r][col] / a[col][col];
            for (int c = col; c < N; ++c) a[r][c] -= factor * a[col][c];
            b[r] -= factor * b[col];
        }
    }
    for (int r = N - 1; r >= 0; --r) {
        double sum = b[r];
        for (int c = r + 1; c < N; ++c) sum -= a[r][c] * x[c];
        x[r] = sum / a[r][r];
    }
    return true;
}
#endif
