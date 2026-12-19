#include <stdio.h>

#define PI 3.14159265358979323846

int main() {
    int n, i;
    long ops;
    double x, s, p, sign;

    printf("n = ");
    scanf("%d", &n);

    ops = 0;
    x = 0.5;
    s = 0;
    p = x;
    sign = 1;
    ops += 4;

    i = 0;
    ops++;
    while (i <= n) {
        ops++;
        s = s + sign / ((2 * i + 1) * p);
        ops += 6;
        p = p * x * x;
        ops += 3;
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
