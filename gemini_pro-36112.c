//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define GRID_SIZE 4
#define NUM_PAIRS 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    bool matched;
    bool revealed;
    int value;
} Cell;

Cell grid[GRID_SIZE][GRID_SIZE];
sem_t io_lock;
sem_t turn_lock;
int current_player = 0;
bool game_over = false;

void init_grid() {
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = i / 2;
    }

    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].matched = false;
            grid[i][j].revealed = false;
            grid[i][j].value = values[i * GRID_SIZE + j];
        }
    }
}

void print_grid() {
    sem_wait(&io_lock);
    printf("  ");
    for (int i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].revealed) {
                printf("%d ", grid[i][j].value);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    sem_post(&io_lock);
}

void* player_thread(void* arg) {
    int player_num = *(int*)arg;

    while (!game_over) {
        sem_wait(&turn_lock);
        if (current_player != player_num) {
            sem_post(&turn_lock);
            continue;
        }

        Position pos1, pos2;
        printf("Player %d's turn:\n", player_num);
        printf("Enter coordinates of first card (x, y): ");
        scanf("%d %d", &pos1.x, &pos1.y);
        printf("Enter coordinates of second card (x, y): ");
        scanf("%d %d", &pos2.x, &pos2.y);

        if (pos1.x < 0 || pos1.x >= GRID_SIZE || pos1.y < 0 || pos1.y >= GRID_SIZE ||
            pos2.x < 0 || pos2.x >= GRID_SIZE || pos2.y < 0 || pos2.y >= GRID_SIZE) {
            printf("Invalid coordinates!\n");
            continue;
        }

        if (grid[pos1.x][pos1.y].revealed || grid[pos2.x][pos2.y].revealed) {
            printf("One or both cards are already revealed!\n");
            continue;
        }

        sem_wait(&io_lock);
        grid[pos1.x][pos1.y].revealed = true;
        grid[pos2.x][pos2.y].revealed = true;
        print_grid();
        sem_post(&io_lock);

        if (grid[pos1.x][pos1.y].value == grid[pos2.x][pos2.y].value) {
            grid[pos1.x][pos1.y].matched = true;
            grid[pos2.x][pos2.y].matched = true;
            printf("Matched!\n");
        } else {
            printf("Not matched!\n");
        }

        current_player = (current_player + 1) % 2;
        sem_post(&turn_lock);
    }

    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    sem_init(&io_lock, 0, 1);
    sem_init(&turn_lock, 0, 1);

    init_grid();
    print_grid();

    int player_nums[2] = {0, 1};
    pthread_t player_threads[2];

    for (int i = 0; i < 2; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, &player_nums[i]);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(player_threads[i], NULL);
    }

    sem_destroy(&io_lock);
    sem_destroy(&turn_lock);

    return 0;
}