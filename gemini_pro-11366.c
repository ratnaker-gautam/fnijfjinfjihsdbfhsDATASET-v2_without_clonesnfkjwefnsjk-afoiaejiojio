//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 4
#define MAX_TURNS 10

typedef struct {
    int row, col;
} Position;

typedef struct {
    int value;
    Position pos;
    int revealed;
} Card;

void shuffle(Card *cards) {
    int i, j, idx;
    Card temp;
    for (i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        idx = rand() % (GRID_SIZE * GRID_SIZE);
        temp = cards[idx];
        cards[idx] = cards[i];
        cards[i] = temp;
    }
}

void print_grid(Card *cards) {
    int i, j;
    printf("  ");
    for (i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
        for (j = 0; j < GRID_SIZE; j++) {
            if (cards[i * GRID_SIZE + j].revealed) {
                printf("%d ", cards[i * GRID_SIZE + j].value);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int get_input(Card *cards) {
    int row, col;
    printf("Enter row and column (separated by a space): ");
    scanf("%d %d", &row, &col);
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        printf("Invalid input\n");
        return -1;
    }
    if (cards[row * GRID_SIZE + col].revealed) {
        printf("Card already revealed\n");
        return -1;
    }
    return row * GRID_SIZE + col;
}

int check_match(Card *cards, int idx1, int idx2) {
    return cards[idx1].value == cards[idx2].value;
}

int play_game(Card *cards) {
    int turns = 0;
    int matches = 0;
    int idx1, idx2;
    while (turns < MAX_TURNS && matches < GRID_SIZE * GRID_SIZE / 2) {
        print_grid(cards);
        idx1 = get_input(cards);
        if (idx1 == -1) {
            continue;
        }
        cards[idx1].revealed = 1;
        print_grid(cards);
        idx2 = get_input(cards);
        if (idx2 == -1) {
            continue;
        }
        cards[idx2].revealed = 1;
        if (check_match(cards, idx1, idx2)) {
            matches++;
            printf("Match found!\n");
        } else {
            printf("No match found\n");
        }
        turns++;
    }
    if (matches == GRID_SIZE * GRID_SIZE / 2) {
        printf("Congratulations! You won the game in %d turns.\n", turns);
    } else {
        printf("Game over! You lost.\n");
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Card cards[GRID_SIZE * GRID_SIZE];
    int i, j, value;
    for (i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        value = (i / 2) + 1;
        cards[i].value = value;
        cards[i].revealed = 0;
    }
    shuffle(cards);
    play_game(cards);
    return 0;
}