//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 50
#define DELAY 500 // in milliseconds

int board[SIZE][SIZE];
int next_board[SIZE][SIZE];

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void update_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int live_neighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                live_neighbors++;
            }
            if (i < SIZE - 1 && board[i + 1][j] == 1) {
                live_neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                live_neighbors++;
            }
            if (j < SIZE - 1 && board[i][j + 1] == 1) {
                live_neighbors++;
            }
            if (live_neighbors == 3) {
                next_board[i][j] = 1;
            } else if (live_neighbors == 2) {
                next_board[i][j] = board[i][j];
            } else {
                next_board[i][j] = 0;
            }
        }
    }
}

void *thread_func(void *arg) {
    while (1) {
        update_board();
        printf("Updating board...\n");
        sleep(DELAY / 1000);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    init_board();
    print_board();

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread_func, NULL);

    while (1) {
        print_board();
        sleep(DELAY / 1000);
    }

    return 0;
}