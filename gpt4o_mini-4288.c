//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4 // Size of the grid
#define TOTAL_CARDS (SIZE * SIZE)
#define CARD_UNREVEALED '_' // Character representing unrevealed cards
#define PAUSE() printf("Press Enter to continue..."); while (getchar() != '\n')

void shuffle(int cards[TOTAL_CARDS]) {
    for (int i = TOTAL_CARDS - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        // Swap cards[i] with cards[j]
        int temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void initialize_cards(int cards[TOTAL_CARDS]) {
    for (int i = 0; i < TOTAL_CARDS / 2; ++i) {
        cards[i * 2] = i + 1;
        cards[i * 2 + 1] = i + 1;
    }
    shuffle(cards);
}

void print_grid(int cards[TOTAL_CARDS], int revealed[TOTAL_CARDS]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            int index = i * SIZE + j;
            if (revealed[index]) {
                printf("%d ", cards[index]);
            } else {
                printf("%c ", CARD_UNREVEALED);
            }
        }
        printf("\n");
    }
}

int check_match(int cards[TOTAL_CARDS], int first, int second) {
    return cards[first] == cards[second];
}

int main() {
    srand(time(NULL));
    
    int cards[TOTAL_CARDS];
    initialize_cards(cards);

    int revealed[TOTAL_CARDS] = {0};
    int found_pairs = 0;

    while (found_pairs < TOTAL_CARDS / 2) {
        print_grid(cards, revealed);
        int first, second;

        printf("Select first card (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &first);
        revealed[first] = 1;
        print_grid(cards, revealed);
        
        printf("Select second card (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &second);
        revealed[second] = 1;
        print_grid(cards, revealed);

        PAUSE();
        
        if (check_match(cards, first, second)) {
            printf("It's a match! You found a pair.\n");
            found_pairs++;
        } else {
            printf("Not a match. Try again.\n");
            revealed[first] = 0;
            revealed[second] = 0;
        }
    }
    
    printf("Congratulations! You've found all pairs!\n");
    return 0;
}