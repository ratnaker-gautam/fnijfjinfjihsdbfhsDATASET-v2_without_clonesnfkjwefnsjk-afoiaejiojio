//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE) / 2
#define WAIT_TIME 3

char board[SIZE][SIZE];
char mask[SIZE][SIZE];
char values[TOTAL_PAIRS * 2];
int pairs_found = 0;
pthread_mutex_t lock;

void initialize_board() {
    // Generate values for the cards
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        values[i] = 'A' + i;
        values[TOTAL_PAIRS + i] = 'A' + i;
    }

    // Shuffle the values
    for (int i = TOTAL_PAIRS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Initialize the board and mask
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
            mask[i][j] = ' ';
        }
    }
}

void print_board() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (mask[i][j] == 'X') {
                printf(" %c ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

void reveal_cards(int row1, int col1, int row2, int col2) {
    pthread_mutex_lock(&lock);
    mask[row1][col1] = 'X';
    mask[row2][col2] = 'X';
    print_board();
    sleep(WAIT_TIME);
    if (board[row1][col1] != board[row2][col2]) {
        mask[row1][col1] = ' ';
        mask[row2][col2] = ' ';
    } else {
        pairs_found++;
    }
    pthread_mutex_unlock(&lock);
}

void *input_thread(void *arg) {
    int row1, col1, row2, col2;

    while (pairs_found < TOTAL_PAIRS) {
        printf("Enter first card coordinates (row and column): ");
        scanf("%d %d", &row1, &col1);
        printf("Enter second card coordinates (row and column): ");
        scanf("%d %d", &row2, &col2);
        
        if (mask[row1][col1] == ' ' && mask[row2][col2] == ' ') {
            reveal_cards(row1, col1, row2, col2);
        } else {
            printf("Invalid input! Cards already revealed or out of range. Try again.\n");
        }
    }
    return NULL;
}

void *game_control_thread(void *arg) {
    while (pairs_found < TOTAL_PAIRS) {
        // Show the initial state of the board after WAIT_TIME
        print_board();
        sleep(1);
    }
    return NULL;
}

int main() {
    srand(time(0));
    pthread_t input_tid, game_tid;

    pthread_mutex_init(&lock, NULL);
    initialize_board();

    // Initialize the board with values
    int k = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = values[k++];
        }
    }

    pthread_create(&game_tid, NULL, game_control_thread, NULL);
    pthread_create(&input_tid, NULL, input_thread, NULL);

    pthread_join(input_tid, NULL);
    pthread_join(game_tid, NULL);

    printf("Congratulations! You've found all pairs!\n");
    pthread_mutex_destroy(&lock);
    return 0;
}