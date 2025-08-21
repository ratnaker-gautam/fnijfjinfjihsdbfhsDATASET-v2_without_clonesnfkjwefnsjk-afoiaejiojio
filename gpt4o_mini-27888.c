//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <signal.h>

#define GRID_SIZE 4
#define TOTAL_PAIRS (GRID_SIZE * GRID_SIZE) / 2

int grid[GRID_SIZE][GRID_SIZE];
int revealed[GRID_SIZE][GRID_SIZE];
pthread_mutex_t lock;
int found_pairs = 0;
int game_over = 0;

void *display_grid(void *arg) {
    while (!game_over) {
        printf("\033[H\033[J"); // Clear screen
        printf("Memory Game\n");
        printf("Found Pairs: %d/%d\n\n", found_pairs, TOTAL_PAIRS); 
        
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (revealed[i][j]) {
                    printf("%2d ", grid[i][j]);
                } else {
                    printf(" * "); // Hidden number
                }
            }
            printf("\n");
        }
        fflush(stdout);
        sleep(1);
    }
    return NULL;
}

void shuffle_grid() {
    int numbers[TOTAL_PAIRS * 2];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        numbers[i] = i + 1;
        numbers[i + TOTAL_PAIRS] = i + 1; // Pairing
    }

    for (int i = TOTAL_PAIRS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = numbers[i * GRID_SIZE + j];
            revealed[i][j] = 0; // Initially hidden
        }
    }
}

void reveal(int x, int y) {
    pthread_mutex_lock(&lock);
    if (!revealed[x][y]) {
        revealed[x][y] = 1;

        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (revealed[i][j] && (i != x || j != y)) {
                    pthread_mutex_unlock(&lock);
                    return;
                }
            }
        }

        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (revealed[i][j]) {
                    int match = 0;
                    for (int k = 0; k < GRID_SIZE; k++) {
                        for (int l = 0; l < GRID_SIZE; l++) {
                            if (revealed[k][l] && grid[k][l] == grid[i][j] && (k != i || l != j)) {
                                match = 1;
                                found_pairs++;
                                break;
                            }
                        }
                    }
                    if (!match) {
                        sleep(2);
                        revealed[i][j] = 0; // No match
                    }
                }
            }
        }
    }
    pthread_mutex_unlock(&lock);
}

void terminate_game(int signum) {
    game_over = 1;
}

int main() {
    srand(time(NULL));
    signal(SIGINT, terminate_game);
    
    shuffle_grid();
    pthread_mutex_init(&lock, NULL);
    
    pthread_t display_thread;
    pthread_create(&display_thread, NULL, display_grid, NULL);

    int x, y;
    while (!game_over && found_pairs < TOTAL_PAIRS) {
        printf("Enter coordinates to reveal (row column): ");
        scanf("%d %d", &x, &y);

        if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
            reveal(x, y);
        } else {
            printf("Invalid coordinates! Try again.\n");
        }
    }

    game_over = 1;
    pthread_join(display_thread, NULL);
    
    printf("Game Over!\n");
    printf("You found %d pairs!\n", found_pairs);
    pthread_mutex_destroy(&lock);
    return 0;
}