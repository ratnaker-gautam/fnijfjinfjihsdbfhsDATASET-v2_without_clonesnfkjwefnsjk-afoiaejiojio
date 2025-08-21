//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card structure
typedef struct {
    int value;   // Card value (2-14)
    int suit;    // Card suit (0-3)
} Card;

// Game state
typedef struct {
    Card deck[52];     // Deck of cards
    int num_flipped;    // Number of cards flipped
    int matches;        // Number of matches found
} GameState;

// Function to initialize the game state
void init_game_state(GameState *state) {
    // Initialize the deck of cards
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 2; j <= 14; j++) {
            state->deck[i * 13 + (j - 2)].value = j;
            state->deck[i * 13 + (j - 2)].suit = i;
        }
    }

    // Shuffle the deck
    srand((unsigned)time(NULL));
    for (i = 0; i < 52; i++) {
        int r = rand() % 52;
        Card temp = state->deck[i];
        state->deck[i] = state->deck[r];
        state->deck[r] = temp;
    }

    // Initialize the number of flipped cards and matches
    state->num_flipped = 0;
    state->matches = 0;
}

// Function to print the game state
void print_game_state(GameState state) {
    int i;

    // Print the deck of cards
    printf("Deck:\n");
    for (i = 0; i < 52; i++) {
        printf("%2d%c ", state.deck[i].value, "SHDC"[state.deck[i].suit]);
        if ((i + 1) % 13 == 0) {
            printf("\n");
        }
    }

    // Print the number of flipped cards and matches
    printf("Number of flipped cards: %d\n", state.num_flipped);
    printf("Number of matches found: %d\n", state.matches);
}

// Function to get the user input
int get_user_input() {
    int input;

    // Get the user input
    printf("Enter a card index (1-52): ");
    scanf("%d", &input);

    // Validate the user input
    if (input < 1 || input > 52) {
        printf("Invalid input. Please enter a valid card index.\n");
        return -1;
    }

    // Return the user input
    return input - 1;
}

// Function to flip a card
void flip_card(GameState *state, int index) {
    // Flip the card
    state->deck[index].value = -state->deck[index].value;
    state->num_flipped++;
}

// Function to check for a match
int check_for_match(GameState state) {
    // Check if the number of flipped cards is even
    if (state.num_flipped % 2 != 0) {
        return 0;
    }

    // Check if the last two flipped cards match
    int index1 = state.num_flipped - 2;
    int index2 = state.num_flipped - 1;
    if (state.deck[index1].value == -state.deck[index2].value) {
        state.matches++;
        return 1;
    } else {
        return 0;
    }
}

// Function to play the game
void play_game() {
    // Initialize the game state
    GameState state;
    init_game_state(&state);

    // Print the game state
    print_game_state(state);

    // Game loop
    while (state.matches < 26) {
        // Get the user input
        int index = get_user_input();

        // Flip the card
        flip_card(&state, index);

        // Print the game state
        print_game_state(state);

        // Check for a match
        if (check_for_match(state)) {
            printf("Match found!\n");
        } else {
            printf("No match found.\n");
        }
    }

    // Game over
    printf("Game over! You found all 26 matches.\n");
}

// Main function
int main() {
    // Play the game
    play_game();

    return 0;
}