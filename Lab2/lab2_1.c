#include <stdio.h>

#define PI 3.14159265358979323846

int main() {
    int n, i, j;
    long ops;
    double x, s, p, sign;

    printf("n = ");
    scanf("%d", &n);

    ops = 0;
    x = 0.5;
    s = 0;
    sign = 1;
    ops += 3;

    i = 0;
    ops++;
    while (i <= n) {
        ops++;
        p = 1;
        ops++;
        j = 1;
        ops++;
        while (j <= 2 * i + 1) {
            ops += 3;
            p = p * x;
            ops += 2;
            j++;
            ops++;
        }
        ops += 3;
        s = s + sign / ((2 * i + 1) * p);
        ops += 6;
        sign = -sign;
        ops += 2;
        i++;
        ops++;
    }
    ops++;

    s = PI / 2 - s;
    ops += 3;

    printf("S = %.7f\n", s);
    printf("operations = %ld\n", ops);
    return 0;
}
