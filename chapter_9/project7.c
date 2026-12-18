/*
 * Fast Recursive Exponentiation
 * Computes x^n in O(log n) multiplications using exponentiation by squaring.
 */

#include <stdio.h>

int power(int x, int n);

int main(void) {
    int x, n;
    printf("Enter a value for x and n: ");
    if (scanf("%d %d", &x, &n) != 2 || n < 0) {
        printf("Invalid input. Please enter integers with n >= 0.\n");
        return 1;
    }

    printf("%d^%d = %d\n", x, n, power(x, n));

    return 0;
}


int power(int x, int n) {
    if (n == 0)
        return 1;

    if (n % 2 == 0) {
        int half = power(x, n / 2);
        return half * half;
    }

    return x * power(x, n - 1);
}