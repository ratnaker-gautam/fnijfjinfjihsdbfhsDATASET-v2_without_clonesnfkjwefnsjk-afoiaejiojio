//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Bingo Card Structure
typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_card(BingoCard *bingo) {
    int numbers_choice[] = {1, 16, 31, 46, 61};
    int num_count = 0;

    // Generate Bingo card with random numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool used[MAX_NUMBER + 1] = {false};
        int base_number = numbers_choice[col];

        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % 15 + base_number;
            } while (used[num]);
            used[num] = true;

            bingo->card[row][col] = num;
            bingo->marked[row][col] = false; // Initialize marked as false
        }
    }

    // Center space is "Free"
    bingo->card[2][2] = 0; // Free space
    bingo->marked[2][2] = true; // Mark it as marked
}

void print_card(BingoCard *bingo) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (bingo->marked[row][col]) {
                printf("[*] ");
            } else if (bingo->card[row][col] == 0) {
                printf("[ ] "); // Free space
            } else {
                printf("[%2d] ", bingo->card[row][col]);
            }
        }
        printf("\n");
    }
}

bool mark_number(BingoCard *bingo, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (bingo->card[row][col] == number) {
                bingo->marked[row][col] = true; // Mark it
                return true;
            }
        }
    }
    return false;
}

bool check_winner(BingoCard *bingo) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((bingo->marked[i][0] && bingo->marked[i][1] && bingo->marked[i][2] &&
             bingo->marked[i][3] && bingo->marked[i][4]) || 
            (bingo->marked[0][i] && bingo->marked[1][i] && bingo->marked[2][i] &&
             bingo->marked[3][i] && bingo->marked[4][i])) {
            return true; // Winner found
        }
    }
    // Check diagonals
    if ((bingo->marked[0][0] && bingo->marked[1][1] && bingo->marked[2][2] &&
         bingo->marked[3][3] && bingo->marked[4][4]) || 
        (bingo->marked[0][4] && bingo->marked[1][3] && bingo->marked[2][2] &&
         bingo->marked[3][1] && bingo->marked[4][0])) {
        return true; // Winner found
    }
    return false;
}

void call_number() {
    int number = rand() % MAX_NUMBER + 1; // Generate a random number between 1 and 75
    printf("Called Number: %d\n", number);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    BingoCard bingo;
    int rounds = 0;
    
    initialize_card(&bingo);
    
    printf("Your Bingo Card:\n");
    print_card(&bingo);
    
    while (true) {
        call_number();
        int number;
        scanf("%d", &number);
        
        if (mark_number(&bingo, number)) {
            printf("Number %d marked!\n", number);
        } else {
            printf("Number %d not found in card!\n", number);
        }
        
        rounds++;
        
        if (check_winner(&bingo)) {
            printf("Bingo! You won in %d rounds!\n", rounds);
            break;
        }
        
        printf("Current Bingo Card:\n");
        print_card(&bingo);
    }
    
    return 0;
}