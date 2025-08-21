//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PAIRS 8
#define BOARD_SIZE (NUM_PAIRS * 2)

enum TileState {
    FACE_DOWN,
    FACE_UP,
    MATCHED
};

struct Tile {
    int number;
    enum TileState state;
};

struct Board {
    struct Tile tiles[BOARD_SIZE];
};

void print_board(const struct Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->tiles[i].state == FACE_DOWN) {
            printf("  ");
        } else {
            printf("%d ", board->tiles[i].number);
        }
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
}

int get_player_choice(void) {
    int choice;
    while (1) {
        printf("Enter the number of the tile you want to flip: ");
        scanf("%d", &choice);
        if (choice < 1 || choice > BOARD_SIZE) {
            printf("Invalid choice. Please enter a number between 1 and %d.\n", BOARD_SIZE);
        } else {
            return choice - 1;
        }
    }
}

void flip_tile(struct Board *board, int index) {
    board->tiles[index].state = FACE_UP;
}

int check_for_match(const struct Board *board, int index1, int index2) {
    return board->tiles[index1].number == board->tiles[index2].number;
}

int main(void) {
    srand(time(NULL));

    struct Board board;

    // Create the deck of tiles.
    for (int i = 0; i < BOARD_SIZE; i++) {
        board.tiles[i].number = i / 2 + 1;
        board.tiles[i].state = FACE_DOWN;
    }

    // Shuffle the deck of tiles.
    for (int i = 0; i < BOARD_SIZE; i++) {
        int j = rand() % BOARD_SIZE;
        struct Tile temp = board.tiles[i];
        board.tiles[i] = board.tiles[j];
        board.tiles[j] = temp;
    }

    // Main game loop.
    int first_choice = -1;
    int second_choice = -1;
    int matches = 0;
    while (matches < NUM_PAIRS) {
        print_board(&board);

        first_choice = get_player_choice();
        flip_tile(&board, first_choice);

        second_choice = get_player_choice();
        flip_tile(&board, second_choice);

        if (check_for_match(&board, first_choice, second_choice)) {
            board.tiles[first_choice].state = MATCHED;
            board.tiles[second_choice].state = MATCHED;
            matches++;
        } else {
            flip_tile(&board, first_choice);
            flip_tile(&board, second_choice);
        }
    }

    printf("Congratulations! You matched all the pairs.\n");

    return 0;
}