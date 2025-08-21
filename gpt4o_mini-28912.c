//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

// Chess board representation
char board[BOARD_SIZE][BOARD_SIZE];
const char *pieces[] = {" ♖ ", " ♘ ", " ♗ ", " ♕ ", " ♔ ", " ♙ ", " ♟ ", " ♞ ", " ♝ ", " ♜ ", " ♛ ", " ♚ "};

// Function to initialize the chessboard
void init_board() {
    const char *initial_setup[BOARD_SIZE][BOARD_SIZE] = {
        {pieces[9], pieces[10], pieces[11], pieces[10], pieces[9], pieces[11], pieces[10], pieces[9]},
        {pieces[5], pieces[5], pieces[5], pieces[5], pieces[5], pieces[5], pieces[5], pieces[5]},
        { "   ", "   ", "   ", "   ", "   ", "   ", "   ", "   " },
        { "   ", "   ", "   ", "   ", "   ", "   ", "   ", "   " },
        { "   ", "   ", "   ", "   ", "   ", "   ", "   ", "   " },
        { "   ", "   ", "   ", "   ", "   ", "   ", "   ", "   " },
        {pieces[1], pieces[2], pieces[3], pieces[2], pieces[1], pieces[3], pieces[2], pieces[1]},
        {pieces[7], pieces[8], pieces[11], pieces[8], pieces[7], pieces[11], pieces[8], pieces[7]}
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initial_setup[i][j];
        }
    }
}

// Function to display the chessboard
void display_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s", board[i][j]);
        }
        printf("\n");
    }
}

// Function for the AI's turn (where the randomness happens)
void ai_turn() {
    int fromX = rand() % 8;
    int fromY = rand() % 8;
    
    int toX = rand() % 8;
    int toY = rand() % 8;

    // Check if the "from" position has a piece
    while (board[fromX][fromY] == "   ") {
        fromX = rand() % 8;
        fromY = rand() % 8;
    }
    
    // Move the piece (yeah, this will probably break the game)
    board[toX][toY] = board[fromX][fromY];
    board[fromX][fromY] = "   ";

    printf("AI moved from (%d, %d) to (%d, %d) like it knows what it's doing!\n", fromX, fromY, toX, toY);
}

// Function for human player's turn
void player_turn() {
    int fromX, fromY, toX, toY;
    printf("Your turn! Enter your move (fromX fromY toX toY): ");
    scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);

    if (board[fromX][fromY] != "   ") {
        board[toX][toY] = board[fromX][fromY];
        board[fromX][fromY] = "   ";
        printf("You moved from (%d, %d) to (%d, %d). Well done, but don't get too confident!\n", fromX, fromY, toX, toY);
    } else {
        printf("Oops! You don't have a piece there. Try again, master of screw-ups!\n");
    }
}

// Main game loop
int main() {
    srand(time(0)); // Seed the random number generator
    init_board();
    printf("Welcome to the Hilarious Chess AI! Let's see how many mistakes we can make!\n");

    while (1) {
        display_board();
        player_turn();
        ai_turn();
    }

    return 0;
}