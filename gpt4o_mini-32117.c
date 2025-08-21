//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_POOL 75 // Number pool from 1 to 75

void initialize_pool(int pool[NUM_POOL]) {
    for (int i = 0; i < NUM_POOL; i++) {
        pool[i] = i + 1;
    }
}

void shuffle_pool(int pool[NUM_POOL]) {
    for (int i = NUM_POOL - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = pool[i];
        pool[i] = pool[j];
        pool[j] = temp;
    }
}

void draw_number(int pool[NUM_POOL], int *index, int *number) {
    if (*index < NUM_POOL) {
        *number = pool[(*index)++];
    } else {
        *number = -1; // No more numbers to draw
    }
}

void print_card(int card[SIZE][SIZE]) {
    printf("Current Bingo Card:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == -1) {
                printf(" X  ");
            } else {
                printf("%-3d ", card[i][j]);
            }
        }
        printf("\n");
    }
}

int check_bingo(int card[SIZE][SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < SIZE; i++) {
        int row_count = 0, col_count = 0;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == -1) row_count++;
            if (card[j][i] == -1) col_count++;
        }
        if (row_count == SIZE || col_count == SIZE) {
            return 1; // Bingo found
        }
    }
    
    // Check diagonals
    int diag_count1 = 0, diag_count2 = 0;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] == -1) diag_count1++;
        if (card[i][SIZE - i - 1] == -1) diag_count2++;
    }
    if (diag_count1 == SIZE || diag_count2 == SIZE) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

void mark_number(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = -1; // Mark the number
                return;
            }
        }
    }
}

void populate_card(int card[SIZE][SIZE], int pool[NUM_POOL]) {
    int used[NUM_POOL] = {0}; // To keep track of used numbers
    int count = 0;

    while (count < SIZE * SIZE) {
        int num = rand() % NUM_POOL; // Get a random index from pool
        if (!used[num]) { // Check if the number has already been used
            card[count / SIZE][count % SIZE] = pool[num];
            used[num] = 1; // Mark it as used
            count++;
        }
    }

    // Center of the card for free space (if needed)
    card[SIZE / 2][SIZE / 2] = -1; // Free space
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    int pool[NUM_POOL];
    int card[SIZE][SIZE] = {0}; // Initialize bingo card
    int index = 0, number = 0;

    printf("--- Post-Apocalyptic Bingo Simulator ---\n");
    printf("In a world ravaged by chaos, a game of luck remains!\n");
    
    initialize_pool(pool);
    shuffle_pool(pool);
    populate_card(card, pool);

    while (1) {
        print_card(card);
        printf("Drawing a number...\n");
        draw_number(pool, &index, &number);

        if (number == -1) {
            printf("All numbers drawn. No more chances!\n");
            break;
        }

        printf("Number drawn: %d\n", number);
        mark_number(card, number);
        
        if (check_bingo(card)) {
            printf("BINGO! Victory amidst the ruins!\n");
            break;
        }
    }

    printf("Bingo session over. Stay alive and keep playing!\n");
    return 0;
}