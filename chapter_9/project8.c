/*
 * Game of Craps
 * Simulates a game of craps with two dice and tracks wins and losses across rounds.
 */

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define DICE_SIDES 6

int roll_dice(void);
bool play_game(void);

int main(void) {
    srand((unsigned) time(NULL));

    int wins = 0, losses = 0;
    char answer;
    int ch;

    do {
        if (play_game()) {
            printf("You win!\n");
            wins++;
        }    
        else {
            printf("You lose!\n");
            losses++;
        }
           
        printf("\nPlay again? ");
        if (scanf(" %c", &answer) != 1)
            break;
        
        while ((ch = getchar()) != '\n' && ch != EOF)
            ; 

    } while(answer == 'y' || answer == 'Y');

    printf("\nWins: %d Losses: %d\n", wins, losses);
    
    return 0;
}

int roll_dice(void) {
    int dice1 = rand() % DICE_SIDES + 1;
    int dice2 = rand() % DICE_SIDES + 1;
    return dice1 + dice2;
}

bool play_game(void) {
    int sum = roll_dice();
    printf("You rolled: %d\n", sum);
    int point;
    switch (sum) {
        case 7: case 11: return true;
        case 2: case 3: case 12: return false;
        default: point = sum; break;
    }
    printf("Your point is %d\n", point);

    for(;;) {
        sum = roll_dice();
        printf("You rolled: %d\n", sum);
        if (sum == point)
            return true;
        else if (sum == 7)
            return false;
    }
}
