/*
 * Recursive Selection Sort
 * Reads up to MAX_SIZE integers from standard input and sorts them in ascending order.
 */

#include <stdio.h>

#define MAX_SIZE 100

void selection_sort(int a[], int n);

int main(void) {
    int numbers[MAX_SIZE];
    int count = 0;
    int ch;

    printf("Enter up to %d numbers separated by spaces: ", MAX_SIZE);
    while (count < MAX_SIZE && scanf("%d", &numbers[count]) == 1) {
        count++;

        while ((ch = getchar()) == ' ' || ch == '\t')
            ;

        if (ch == '\n' || ch == EOF)
            break;

        // Push the first character of the next number back into the input buffer
        ungetc(ch, stdin);
    }

    selection_sort(numbers, count);

    printf("In sorted order:");
    for (int i = 0; i < count; i++)
        printf(" %d", numbers[i]);
    putchar('\n');

    return 0;
}

void selection_sort(int a[], int n) {
    if (n <= 1)
        return;

    int max_idx = 0;
    for (int i = 1; i < n; i++) {
        if (a[i] > a[max_idx])
            max_idx = i;
    }

    if (max_idx != n - 1) {
        int temp = a[n - 1];
        a[n - 1] = a[max_idx];
        a[max_idx] = temp;
    }

    selection_sort(a, n - 1);
}