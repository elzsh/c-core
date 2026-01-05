#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_SUITS 4
#define NUM_RANKS 13

bool read_value(char message[], int* target) {
    char input[50];

    printf("%s: ", message);

    if (!fgets(input, sizeof(input), stdin)) {
        fprintf(stderr, "Error reading input.\n");
        return false;
    }

    input[strcspn(input, "\n")] = '\0';

    if (sscanf(input, "%d", target) != 1) {
        fprintf(stderr, "Invalid input format.\n");
        return false;
    }

    return true;
}

int main(void) {
    int num_cards, suit, rank;
    bool in_hand[NUM_SUITS][NUM_RANKS] = {false};
    const char rank_code[] = {'2', '3', '4', '5', '6', '7', '8',
                              '9', 't', 'j', 'q', 'k', 'a'};
    const char suit_code[] = {'c', 'd', 'h', 's'};

    srand((unsigned)time(NULL));

    if (!read_value("Enter number of cards in hand", &num_cards)) {
        return EXIT_FAILURE;
    }

    printf("Your hand:");
    while (num_cards > 0) {
        rank = rand() % NUM_RANKS;
        suit = rand() % NUM_SUITS;

        if (!in_hand[suit][rank]) {
            in_hand[suit][rank] = true;
            num_cards--;
            printf(" %c%c", rank_code[rank], suit_code[suit]);
        }
    }
    printf("\n");

    return 0;
}
