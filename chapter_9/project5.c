/*
 * Magic Square
 * Generates and prints an n x n magic square for an odd integer n (1..99).
 */

#include <stdio.h>

void create_magic_square(int n, int magic_square[n][n]);
void print_magic_square(int n, int magic_square[n][n]);

int main(void) {
    int n;
    printf("Enter size of magic square (odd number between 1 and 99): ");
    if (scanf("%d", &n) != 1 || n > 99 || n < 1 || n % 2 == 0) return 1;

    int array[n][n];

    create_magic_square(n, array);
    print_magic_square(n, array);
    
    return 0;
}

void create_magic_square(int n, int magic_square[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) 
            magic_square[i][j] = 0;
    }
    
    int row = 0, col = n / 2;
    magic_square[row][col] = 1;

    for (int num = 2; num <= n * n; num++) {
        int next_row = row - 1;
        int next_col = col + 1;

        if (next_row < 0) next_row = n - 1;
        if (next_col == n) next_col = 0;
        
        if (magic_square[next_row][next_col] == 0) {
            row = next_row;
            col = next_col;
        } else {
            row += 1;
            if (row == n) row = 0;
        }
        magic_square[row][col] = num;  
    }
}

void print_magic_square(int n, int magic_square[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%5d", magic_square[i][j]);
        }
        putchar('\n');
    }
}