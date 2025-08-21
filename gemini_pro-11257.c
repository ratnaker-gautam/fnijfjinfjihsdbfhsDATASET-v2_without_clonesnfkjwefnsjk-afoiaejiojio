//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card structure
typedef struct card {
    int value;
    int is_face_up;
} card;

// Game state structure
typedef struct game_state {
    card deck[52];
    card board[16];
    int moves;
    int matches;
} game_state;

// Function prototypes
void init_game(game_state *state);
void print_board(game_state *state);
void flip_card(game_state *state, int index);
int check_match(game_state *state);
int game_over(game_state *state);

// Main game loop
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game state
    game_state state;
    init_game(&state);

    // Game loop
    while (!game_over(&state)) {
        // Print the board
        print_board(&state);

        // Get the user's input
        int index1, index2;
        printf("Enter two card indices (0-15): ");
        scanf("%d %d", &index1, &index2);

        // Flip the cards
        flip_card(&state, index1);
        flip_card(&state, index2);

        // Check for a match
        int match = check_match(&state);
        if (match) {
            state.matches++;
            printf("Match!\n");
        } else {
            // Flip the cards back down
            flip_card(&state, index1);
            flip_card(&state, index2);
            printf("No match.\n");
        }

        // Increment the number of moves
        state.moves++;
    }

    // Print the final board
    print_board(&state);

    // Print the game results
    printf("Game over! You made %d moves and found %d matches.\n", state.moves, state.matches);

    return 0;
}

// Initialize the game state
void init_game(game_state *state) {
    // Create the deck of cards
    int values[] = {1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
    for (int i = 0; i < 52; i++) {
        state->deck[i].value = values[i % 26];
        state->deck[i].is_face_up = 0;
    }

    // Shuffle the deck
    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;
        card temp = state->deck[i];
        state->deck[i] = state->deck[r];
        state->deck[r] = temp;
    }

    // Deal the cards to the board
    for (int i = 0; i < 16; i++) {
        state->board[i] = state->deck[i];
    }

    // Initialize the game state
    state->moves = 0;
    state->matches = 0;
}

// Print the board
void print_board(game_state *state) {
    for (int i = 0; i < 16; i++) {
        if (state->board[i].is_face_up) {
            printf("%2d ", state->board[i].value);
        } else {
            printf("XX ");
        }
        if (i % 4 == 3) {
            printf("\n");
        }
    }
}

// Flip a card
void flip_card(game_state *state, int index) {
    state->board[index].is_face_up = !state->board[index].is_face_up;
}

// Check for a match
int check_match(game_state *state) {
    // Get the indices of the two face-up cards
    int index1 = -1, index2 = -1;
    for (int i = 0; i < 16; i++) {
        if (state->board[i].is_face_up) {
            if (index1 == -1) {
                index1 = i;
            } else if (index2 == -1) {
                index2 = i;
                break;
            }
        }
    }

    // Check if the cards match
    return state->board[index1].value == state->board[index2].value;
}

// Check if the game is over
int game_over(game_state *state) {
    return state->matches == 8;
}