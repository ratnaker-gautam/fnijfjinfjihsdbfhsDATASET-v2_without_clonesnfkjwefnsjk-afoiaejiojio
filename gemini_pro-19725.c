//GEMINI-pro DATASET v1.0 Category: Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A constellation of sparkling stars
typedef struct {
    int x, y;
    char symbol;
} Star;

// The player's ship, a vessel of dreams
typedef struct {
    int x, y;
    char symbol;
} Ship;

// The game's state, a tapestry of cosmic wonder
typedef struct {
    Star stars[100];
    Ship ship;
    int score;
    int level;
} GameState;

// Initialize the game state with a celestial embrace
void initializeGameState(GameState *state) {
    int i;

    // Scatter stars across the heavens
    for (i = 0; i < 100; i++) {
        state->stars[i].x = rand() % 80;
        state->stars[i].y = rand() % 25;
        state->stars[i].symbol = '*';
    }

    // Place the ship at the heart of the galaxy
    state->ship.x = 40;
    state->ship.y = 12;
    state->ship.symbol = '<';

    // Start with a score of cosmic proportions
    state->score = 0;

    // Begin at the first level of celestial exploration
    state->level = 1;
}

// Display the game state, a celestial canvas
void displayGameState(GameState *state) {
    int i;

    // Paint the night sky with twinkling stars
    for (i = 0; i < 100; i++) {
        printf("%c", state->stars[i].symbol);
    }

    // Show the player's ship, a beacon of hope
    printf("\n");
    for (i = 0; i < 80; i++) {
        if (i == state->ship.x) {
            printf("%c", state->ship.symbol);
        } else {
            printf(" ");
        }
    }

    // Display the score, a testament to cosmic adventure
    printf("\nScore: %d\n", state->score);

    // Indicate the level, a measure of celestial mastery
    printf("Level: %d\n", state->level);
}

// Handle player input, a celestial dance
void handleInput(GameState *state) {
    char input;

    // Await the player's command
    printf("Enter a command (a/d/q): ");
    scanf(" %c", &input);

    // Move the ship with celestial grace
    switch (input) {
        case 'a':
            if (state->ship.x > 0) {
                state->ship.x--;
            }
            break;
        case 'd':
            if (state->ship.x < 79) {
                state->ship.x++;
            }
            break;
        case 'q':
            exit(0);
            break;
    }
}

// Update the game state, a cosmic choreography
void updateGameState(GameState *state) {
    int i;

    // Check for collisions between the ship and stars
    for (i = 0; i < 100; i++) {
        if (state->ship.x == state->stars[i].x && state->ship.y == state->stars[i].y) {
            // The ship has collected a star
            state->score += 100;

            // Remove the star from the sky
            state->stars[i].symbol = ' ';
        }
    }

    // Increase the level when the player reaches a certain score
    if (state->score >= 1000) {
        state->level++;
    }
}

// The main function, a celestial overture
int main() {
    GameState state;

    // Initialize the game state with cosmic elegance
    initializeGameState(&state);

    // Display the game state, a celestial tapestry
    displayGameState(&state);

    // Handle player input, a cosmic dance
    handleInput(&state);

    // Update the game state, a cosmic choreography
    updateGameState(&state);

    // Repeat until the player's journey ends
    while (1) {
        // Display the game state, a celestial tapestry
        displayGameState(&state);

        // Handle player input, a cosmic dance
        handleInput(&state);

        // Update the game state, a cosmic choreography
        updateGameState(&state);
    }

    return 0;
}