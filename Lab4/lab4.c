#include <stdio.h>

#define M 7
#define N 9

int main() {
    double a[M][N] = {
        {-9.0,  1.0, -9.0, -7.0,  6.0, -3.0, -1.0, -6.0, -4.0},
        {-5.0,  6.0, -8.0, -6.0,  7.0, -2.0,  2.0, -4.0, -3.0},
        {-2.0,  7.0, -7.0, -5.0,  8.0, -1.0,  2.0, -2.0, -2.0},
        { 3.0,  8.0, -6.0, -4.0,  9.0, -0.01, 2.0,  5.0,  0.0},
        { 7.0,  9.0, -5.0, -3.0, 10.0,  5.01, 2.0,  5.01, 5.01},
        { 8.0, 10.0, -4.0, -2.0, 11.0,  6.0,  2.0,  7.0,  6.0},
        { 9.0, 11.0,  4.5, -1.0, 12.0,  7.0,  9.0,  8.0,  7.0}
    };
    int i, j, l, r, mid, found, steps;

    printf("Matrix:\n");
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            printf("%7.2f", a[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    for (j = 0; j < N; j++) {
        l = 0;
        r = M - 1;
        found = -1;
        steps = 0;
        while (l <= r && found == -1) {
            mid = (l + r) / 2;
            steps++;
            if (a[mid][j] < 0) {
                l = mid + 1;
            } else if (a[mid][j] > 5) {
                r = mid - 1;
            } else {
                found = mid;
            }
        }
        if (found != -1) {
            printf("Column %d: found %.2f at (%d, %d), steps: %d\n", j + 1, a[found][j], found + 1, j + 1, steps);
        } else {
            printf("Column %d: not found, steps: %d\n", j + 1, steps);
        }
    }

    return 0;
}
