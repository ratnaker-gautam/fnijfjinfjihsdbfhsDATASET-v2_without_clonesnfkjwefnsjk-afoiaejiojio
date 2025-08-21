//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4 // Size of the grid (4x4)
#define TOTAL_CARDS (SIZE * SIZE)
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int id;
    int revealed;
} Card;

void initialize_deck(Card cards[]) {
    int index = 0;
    for (int i = 0; i < TOTAL_CARDS / 2; i++) {
        cards[index].id = i;
        snprintf(cards[index].name, NAME_LENGTH, "Card %d", i + 1);
        cards[index].revealed = 0;
        index++;
        cards[index].id = i;
        snprintf(cards[index].name, NAME_LENGTH, "Card %d", i + 1);
        cards[index].revealed = 0;
        index++;
    }
}

void shuffle_deck(Card cards[]) {
    srand(time(NULL));
    for (int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void print_board(Card cards[]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int index = i * SIZE + j;
            if (cards[index].revealed) {
                printf("%s\t", cards[index].name);
            } else {
                printf("****\t");
            }
        }
        printf("\n");
    }
}

int flip_card(Card cards[], int position) {
    if (position < 0 || position >= TOTAL_CARDS) {
        printf("Invalid position!\n");
        return -1;
    }
    if (cards[position].revealed) {
        printf("Card already revealed!\n");
        return -1;
    }
    cards[position].revealed = 1;
    return cards[position].id;
}

void reset_cards(Card cards[]) {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        cards[i].revealed = 0;
    }
}

int is_game_over(Card cards[]) {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        if (!cards[i].revealed) {
            return 0; // Game isn't over
        }
    }
    return 1; // All cards are revealed
}

int main() {
    Card cards[TOTAL_CARDS];
    initialize_deck(cards);
    shuffle_deck(cards);
    
    int first_choice, second_choice;
    int pairs_found = 0;

    printf("Welcome to the Visionary Memory Game!\n\n");

    while (!is_game_over(cards)) {
        print_board(cards);
        printf("Select your first card (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &first_choice);
        
        if (flip_card(cards, first_choice) == -1) {
            continue;
        }
        
        print_board(cards);
        printf("Select your second card (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &second_choice);
        
        int first_id = flip_card(cards, first_choice);
        int second_id = flip_card(cards, second_choice);
        
        if (first_id == -1 || second_id == -1) {
            continue;
        }
        
        if (first_id == second_id) {
            printf("You found a pair!\n\n");
            pairs_found++;
        } else {
            printf("Not a match!\n");
            cards[first_choice].revealed = 0; // Hide again
            cards[second_choice].revealed = 0; // Hide again
        }
    }

    printf("Congratulations! You found all pairs!\n");
    printf("Total pairs found: %d\n", pairs_found);
    return 0;
}