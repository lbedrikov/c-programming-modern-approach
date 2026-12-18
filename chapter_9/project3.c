/*
 * Random Walk
 * Generates a random walk across a 10x10 grid using letters A through Z.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generate_random_walk(char walk[SIZE][SIZE]);
void print_array(const char walk[SIZE][SIZE]);

int main(void) {
    srand((unsigned) time(NULL));
    char field[SIZE][SIZE];

    generate_random_walk(field);
    print_array(field);    

    return 0;
}

void generate_random_walk(char walk[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            walk[i][j] = '.';
    
    walk[0][0] = 'A';
    int row = 0, col = 0;

    for (char letter = 'B'; letter <= 'Z'; letter++) {
        bool tried[4] = {false};
        int tried_count = 0;
        bool moved = false;

        while (!moved && tried_count < 4) {
            int direction = rand() % 4;

            if (tried[direction]) {
                continue;
            }

            tried[direction] = true;
            tried_count++;

            int next_row = row, next_col = col;

            switch (direction) {
                case 0: next_row--; break;
                case 1: next_row++; break;
                case 2: next_col--; break;
                case 3: next_col++; break;
            }

            if (next_row >= 0 && next_row <= SIZE - 1 && 
                next_col >= 0 && next_col <= SIZE - 1 &&
                walk[next_row][next_col] == '.'
            ) {
                row = next_row;
                col = next_col;
                walk[row][col] = letter;
                moved = true;
            }   
        }    
        
        if (!moved) {
            break; // Dead end! Exiting the loop of letters
        }
    }
}

void print_array(const char walk[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%c ", walk[i][j]);
        putchar('\n');
    }
}