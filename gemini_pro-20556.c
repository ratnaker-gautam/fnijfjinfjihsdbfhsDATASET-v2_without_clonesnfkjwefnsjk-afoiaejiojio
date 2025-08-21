//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRID_SIZE 4
#define NUM_PAIRS 8

// Data structures
typedef struct {
    int row;
    int col;
} Coordinate;

typedef struct {
    Coordinate position;
    int value;
} Card;

// Function prototypes
void initialize_deck(Card deck[]);
void shuffle_deck(Card deck[]);
void print_deck(Card deck[]);
void print_grid(Card grid[][GRID_SIZE]);
int get_user_input();
int check_match(Card card1, Card card2);
void update_grid(Card grid[][GRID_SIZE], Coordinate coord1, Coordinate coord2);
int check_game_over(Card grid[][GRID_SIZE]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the deck of cards
    Card deck[NUM_PAIRS * 2];
    initialize_deck(deck);

    // Shuffle the deck of cards
    shuffle_deck(deck);

    // Print the initial deck of cards
    printf("Initial deck of cards:\n");
    print_deck(deck);

    // Create the game grid
    Card grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].position.row = i;
            grid[i][j].position.col = j;
            grid[i][j].value = -1;
        }
    }

    // Print the initial game grid
    printf("Initial game grid:\n");
    print_grid(grid);

    // Start the game loop
    int game_over = 0;
    while (!game_over) {
        // Get the user's first input
        int row1, col1;
        printf("Enter the row and column of the first card (e.g. 1 2): ");
        scanf("%d %d", &row1, &col1);

        // Check if the first input is valid
        if (row1 < 1 || row1 > GRID_SIZE || col1 < 1 || col1 > GRID_SIZE) {
            printf("Invalid input. Please enter a valid row and column.\n");
            continue;
        }

        // Get the user's second input
        int row2, col2;
        printf("Enter the row and column of the second card (e.g. 1 2): ");
        scanf("%d %d", &row2, &col2);

        // Check if the second input is valid
        if (row2 < 1 || row2 > GRID_SIZE || col2 < 1 || col2 > GRID_SIZE) {
            printf("Invalid input. Please enter a valid row and column.\n");
            continue;
        }

        // Check if the two inputs are the same
        if (row1 == row2 && col1 == col2) {
            printf("You can't select the same card twice. Please enter two different cards.\n");
            continue;
        }

        // Update the game grid
        update_grid(grid, (Coordinate) {row1, col1}, (Coordinate) {row2, col2});

        // Print the updated game grid
        printf("Updated game grid:\n");
        print_grid(grid);

        // Check if there is a match
        int match = check_match(grid[row1 - 1][col1 - 1], grid[row2 - 1][col2 - 1]);

        // If there is a match, remove the cards from the grid
        if (match) {
            grid[row1 - 1][col1 - 1].value = -1;
            grid[row2 - 1][col2 - 1].value = -1;
        }

        // Check if the game is over
        game_over = check_game_over(grid);
    }

    // Print the final game grid
    printf("Final game grid:\n");
    print_grid(grid);

    // Print the winning message
    printf("Congratulations! You have won the game!\n");

    return 0;
}

// Function to initialize the deck of cards
void initialize_deck(Card deck[]) {
    int value = 1;
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        deck[i].value = value;
        if (i % 2 == 1) {
            value++;
        }
    }
}

// Function to shuffle the deck of cards
void shuffle_deck(Card deck[]) {
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int r = rand() % (NUM_PAIRS * 2);
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to print the deck of cards
void print_deck(Card deck[]) {
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        printf("%d ", deck[i].value);
    }
    printf("\n");
}

// Function to print the game grid
void print_grid(Card grid[][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].value == -1) {
                printf("  ");
            } else {
                printf("%d ", grid[i][j].value);
            }
        }
        printf("\n");
    }
}

// Function to get the user's input
int get_user_input() {
    int input;
    scanf("%d", &input);
    return input;
}

// Function to check if two cards match
int check_match(Card card1, Card card2) {
    return card1.value == card2.value;
}

// Function to update the game grid
void update_grid(Card grid[][GRID_SIZE], Coordinate coord1, Coordinate coord2) {
    grid[coord1.row - 1][coord1.col - 1].value = grid[coord2.row - 1][coord2.col - 1].value;
}

// Function to check if the game is over
int check_game_over(Card grid[][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].value != -1) {
                return 0;
            }
        }
    }
    return 1;
}