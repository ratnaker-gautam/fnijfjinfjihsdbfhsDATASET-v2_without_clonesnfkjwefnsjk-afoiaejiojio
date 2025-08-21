//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct card {
    int value;
    int visible;
};

struct game {
    struct card deck[52];
    int num_visible;
    int num_matched;
};

void shuffle(struct game *game) {
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        struct card temp = game->deck[i];
        game->deck[i] = game->deck[j];
        game->deck[j] = temp;
    }
}

void deal(struct game *game) {
    for (int i = 0; i < 16; i++) {
        game->deck[i].visible = 0;
    }
    game->num_visible = 0;
    game->num_matched = 0;
}

void display(struct game *game) {
    for (int i = 0; i < 16; i++) {
        if (game->deck[i].visible) {
            printf("%2d ", game->deck[i].value);
        } else {
            printf("## ");
        }
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    struct game game;
    for (int i = 0; i < 52; i++) {
        game.deck[i].value = (i % 13) + 1;
    }
    shuffle(&game);
    deal(&game);
    while (game.num_matched < 8) {
        display(&game);
        int row1, col1, row2, col2;
        printf("Enter the row and column of the first card: ");
        scanf("%d %d", &row1, &col1);
        printf("Enter the row and column of the second card: ");
        scanf("%d %d", &row2, &col2);
        if (game.deck[row1 * 4 + col1].value == game.deck[row2 * 4 + col2].value) {
            game.deck[row1 * 4 + col1].visible = 1;
            game.deck[row2 * 4 + col2].visible = 1;
            game.num_visible += 2;
            game.num_matched++;
        } else {
            printf("Try again!\n");
        }
    }
    printf("Congratulations! You win!\n");
    return 0;
}