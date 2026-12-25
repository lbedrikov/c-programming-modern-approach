/* Modify the poker.c program of Section 10.5 by moving all external variables into main
and modifying functions so that they communicate by passing arguments. The
analyze_hand function needs to change the straight, flush, four, three, and
pairs variables, so it will have to be passed pointers to those variables. */

/* Classifies a poker hand */

#include <stdbool.h> /* C99 only */
#include <stdio.h>
#include <stdlib.h>

#define NUM_ATTRS 2
#define NUM_CARDS 5
#define RANK 0
#define SUIT 1

/* prototypes */
void read_cards(int hand[NUM_CARDS][NUM_ATTRS]);
void analyze_hand(const int hand[NUM_CARDS][NUM_ATTRS], 
                  bool *straight, bool *flush, bool *four, bool *three, bool *royal, int *pairs);
void print_result(bool straight, bool flush, bool four, bool three, bool royal, int pairs);

/**********************************************************
 * main: Calls read_cards, analyze_hand, and print_result *
 *       repeatedly.                                      *
 **********************************************************/
int main(void) {
    bool straight, flush, four, three, royal;
    int pairs; /* can be 0, 1, or 2 */
    int hand[NUM_CARDS][NUM_ATTRS];

    for (;;) {
        read_cards(hand);
        analyze_hand(hand, &straight, &flush, &four, &three, &royal, &pairs);
        print_result(straight, flush, four, three, royal, pairs);
    }
}

/**********************************************************
 * read_cards: Reads the cards into parameter hand;       *
 *             check for bad cards and duplicate cards.    * 
 **********************************************************/
void read_cards(int hand[NUM_CARDS][NUM_ATTRS]) {
    char ch, rank_ch, suit_ch;
    int rank = 0, suit = 0;
    bool bad_card, duplicate_flag;
    int cards_read = 0;

    while (cards_read < NUM_CARDS) {
        bad_card = false;
        duplicate_flag = false;

        printf("Enter a card: ");

        rank_ch = getchar();
        switch (rank_ch) {
            case '0':           exit(EXIT_SUCCESS);
            case '2':           rank = 0; break;
            case '3':           rank = 1; break;
            case '4':           rank = 2; break;
            case '5':           rank = 3; break;
            case '6':           rank = 4; break;
            case '7':           rank = 5; break;
            case '8':           rank = 6; break;
            case '9':           rank = 7; break;
            case 't': case 'T': rank = 8; break;
            case 'j': case 'J': rank = 9; break;
            case 'q': case 'Q': rank = 10; break;
            case 'k': case 'K': rank = 11; break;
            case 'a': case 'A': rank = 12; break;
            default:            bad_card = true;
        }

        suit_ch = getchar();
        switch (suit_ch) {
            case 'c': case 'C': suit = 0; break;
            case 'd': case 'D': suit = 1; break;
            case 'h': case 'H': suit = 2; break;
            case 's': case 'S': suit = 3; break;
            default:            bad_card = true;
        }

        while ((ch = getchar()) != '\n')
            if (ch != ' ') bad_card = true;

        for (int i = 0; i < cards_read; i++) {
            if (hand[i][RANK] == rank && hand[i][SUIT] == suit)
                duplicate_flag = true;      
        }

        if (!bad_card && !duplicate_flag) {
            hand[cards_read][RANK] = rank;
            hand[cards_read][SUIT] = suit;             
            cards_read++;
        } else if (bad_card)
            printf("Bad card; ignored.\n");
        else if (duplicate_flag)
            printf("Duplicate card; ignored.\n");
    }
}

/**********************************************************
 * analyze_hand: Determines whether the hand contains a   *
 *               straight, a flush, four-of-a-kind,       *
 *               and/or three-of-a-kind; determines the   *
 *               number of pairs; stores the results into *
 *               the variables pointed to by straight,    *
 *               flush, four, three, and pairs.           *
 **********************************************************/
void analyze_hand(const int hand[NUM_CARDS][NUM_ATTRS],
                  bool *straight, bool *flush, bool *four, bool *three, bool *royal, int *pairs) 
{
    int rank, suit, i, j, matches;
    int min_rank = hand[0][RANK];
    int max_rank = hand[0][RANK];
    int rank_sum = 0;

    *straight = false;
    *flush = true;
    *four = false;
    *three = false;
    *royal = false;
    *pairs = 0;

    /* check for flush */
    suit = hand[0][SUIT];
    for (i = 1; i < NUM_CARDS; i++) {
        if (hand[i][SUIT] != suit) {
            *flush = false;
            break;
        }
    }     

    /* check for 4-of-a-kind, 3-of-a-kind, pairs, and track min/max rank */
    for (i = 0; i < NUM_CARDS; i++) {
        rank = hand[i][RANK];
        rank_sum += rank;
        if (rank < min_rank) min_rank = rank;
        if (rank > max_rank) max_rank = rank;

        matches = 0;
        for(j = 0; j < NUM_CARDS; j++) {
            if (hand[j][RANK] == rank)
                matches++; 
        } 

        if (matches == 4) *four = true;
        if (matches == 3) *three = true;
        if (matches == 2) (*pairs)++;
    }
    
    /* each pair is counted twice (once for each card in the pair) */
    *pairs /= 2;

    /* check for straight: all 5 ranks are distinct and max_rank - min_rank == 4 */
    if (!*four && !*three && *pairs == 0 && 
        (max_rank - min_rank == NUM_CARDS - 1 || rank_sum == 18))
        *straight = true;

    /* royal flush */
    if (*straight && *flush && min_rank == 8)
        *royal = true;
}

/**********************************************************
 * print_result: Print classification of the hand,        *
 *               based on values of parameters straight,  *
 *               flush, four, three, and pairs.           *
 **********************************************************/
void print_result(bool straight, bool flush, bool four, bool three, bool royal, int pairs) {
    if (royal) printf("Royal flush");
    else if (straight && flush) printf("Straight flush");
    else if (four)         printf("Four of a kind");
    else if (three &&
             pairs == 1)   printf("Full house");
    else if (flush)        printf("Flush");
    else if (straight)     printf("Straight");
    else if (three)        printf("Three of a kind");
    else if (pairs == 2)   printf("Two pairs");
    else if (pairs == 1)   printf("Pair");
    else                   printf("High card");

    printf("\n\n");
}