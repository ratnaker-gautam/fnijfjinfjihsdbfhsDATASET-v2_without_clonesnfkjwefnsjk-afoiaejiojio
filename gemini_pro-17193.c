//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card struct
typedef struct card {
    int value;
    char suit;
    int is_flipped;
} card;

// Game state struct
typedef struct game_state {
    card deck[52];
    int num_flipped;
    int num_matched;
    int player_turn;
} game_state;

// Function to initialize the game state
void init_game_state(game_state *state) {
    // Initialize the deck
    int i, j, k;
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 2; j <= 14; j++) {
            state->deck[k].value = j;
            state->deck[k].suit = "SHCD"[i];
            state->deck[k].is_flipped = 0;
            k++;
        }
    }

    // Shuffle the deck
    srand(time(NULL));
    for (i = 0; i < 52; i++) {
        int r = rand() % 52;
        card tmp = state->deck[i];
        state->deck[i] = state->deck[r];
        state->deck[r] = tmp;
    }

    // Initialize the game state
    state->num_flipped = 0;
    state->num_matched = 0;
    state->player_turn = 1;
}

// Function to print the game state
void print_game_state(game_state *state) {
    int i;
    printf("Player %d's turn.\n", state->player_turn);
    for (i = 0; i < 52; i++) {
        if (state->deck[i].is_flipped) {
            printf("%d%c ", state->deck[i].value, state->deck[i].suit);
        } else {
            printf("XX ");
        }
        if ((i + 1) % 13 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

// Function to get the user's input
void get_user_input(game_state *state) {
    int card1, card2;
    printf("Enter the first card (row, column): ");
    scanf("%d %d", &card1, &card2);
    printf("Enter the second card (row, column): ");
    scanf("%d %d", &card2, &card2);

    // Flip the cards
    state->deck[card1].is_flipped = 1;
    state->deck[card2].is_flipped = 1;

    // Check if the cards match
    if (state->deck[card1].value == state->deck[card2].value) {
        // The cards match!
        state->num_matched += 2;
        printf("Match!\n");
    } else {
        // The cards do not match
        state->deck[card1].is_flipped = 0;
        state->deck[card2].is_flipped = 0;
        printf("No match.\n");
    }

    // Switch the player's turn
    state->player_turn = 3 - state->player_turn;
}

// Function to check if the game is over
int is_game_over(game_state *state) {
    return state->num_matched == 52;
}

int main() {
    // Initialize the game state
    game_state state;
    init_game_state(&state);

    // Print the game state
    print_game_state(&state);

    // While the game is not over
    while (!is_game_over(&state)) {
        // Get the user's input
        get_user_input(&state);

        // Print the game state
        print_game_state(&state);
    }

    // Print the game over message
    printf("Game over!\n");

    return 0;
}