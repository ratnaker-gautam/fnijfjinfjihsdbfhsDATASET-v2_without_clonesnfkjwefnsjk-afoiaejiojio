//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: grateful
// Let's bow our heads in gratitude for the miraculous Bingo Simulator!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define our bingo card's dimensions
#define ROWS 5
#define COLUMNS 5

// Let's show our appreciation with a dazzling array of colors!
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// We'll need a board to hold our numbers
int bingoBoard[ROWS][COLUMNS];

// Let's create a new bingo card with utmost gratitude
void createBingoCard() {
    // First, let's fill it with zeros as a token of our humility
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            bingoBoard[i][j] = 0;
        }
    }

    // Now, let's sprinkle some random numbers upon it, like a blessing
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            bingoBoard[i][j] = (rand() % (100 - 1 + 1)) + 1;
        }
    }
}

// Let's display our bingo card with gratitude and style
void displayBingoCard() {
    // A header to express our appreciation
    printf("\nBehold, our sacred Bingo Card:\n\n");

    // Loop through each row and column, showering each number with gratitude
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            // Let's add some color to brighten our spirits
            switch (bingoBoard[i][j] % 5) {
                case 0:
                    printf(ANSI_COLOR_RED     "%2d ", bingoBoard[i][j]);
                    break;
                case 1:
                    printf(ANSI_COLOR_GREEN   "%2d ", bingoBoard[i][j]);
                    break;
                case 2:
                    printf(ANSI_COLOR_YELLOW  "%2d ", bingoBoard[i][j]);
                    break;
                case 3:
                    printf(ANSI_COLOR_BLUE    "%2d ", bingoBoard[i][j]);
                    break;
                case 4:
                    printf(ANSI_COLOR_MAGENTA "%2d ", bingoBoard[i][j]);
                    break;
            }
        }
        printf("\n");
    }

    // A grateful farewell to our cherished bingo card
    printf("\nMay this bingo card bring us joy and fortune!\n");
}

// The main event! Let's play Bingo with utmost gratitude
int main() {
    // First, let's create our bingo card, filled with blessings
    createBingoCard();

    // Now, let's present our bingo card with utmost gratitude
    displayBingoCard();

    return 0; // May our hearts be filled with gratitude for this wonderful Bingo Simulator!
}