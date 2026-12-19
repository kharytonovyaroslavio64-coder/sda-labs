#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 7

int cmp, swp;

void print(int a[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }
    printf("diag: ");
    for (i = 0; i < N; i++)
        printf("%d ", a[N - 1 - i][i]);
    printf("\n\n");
}

void sort(int a[N][N]) {
    int i, k, r, t;
    cmp = 0;
    swp = 0;
    r = N - 1;
    while (r > 0) {
        k = 0;
        for (i = 0; i < r; i++) {
            cmp++;
            if (a[N - 1 - i][i] > a[N - 2 - i][i + 1]) {
                t = a[N - 1 - i][i];
                a[N - 1 - i][i] = a[N - 2 - i][i + 1];
                a[N - 2 - i][i + 1] = t;
                k = i;
                swp++;
            }
        }
        r = k;
    }
}

void fill(int a[N][N]) {
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            a[i][j] = rand() % 90 + 10;
}

void test(int a[N][N]) {
    print(a);
    sort(a);
    print(a);
    printf("comparisons: %d, swaps: %d\n\n", cmp, swp);
}

int main() {
    int a[N][N];
    int i;

    srand(time(NULL));

    fill(a);
    for (i = 0; i < N; i++)
        a[N - 1 - i][i] = i + 1;
    printf("Test 1 (vidsortovana)\n");
    test(a);

    fill(a);
    printf("Test 2 (vypadkova)\n");
    test(a);

    fill(a);
    for (i = 0; i < N; i++)
        a[N - 1 - i][i] = N - i;
    printf("Test 3 (oberneno)\n");
    test(a);

    return 0;
}
