//Falcon-180B DATASET v1.0 Category: Table Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 10
#define NUM_COLS 10

int board[NUM_ROWS][NUM_COLS];
int turn;
int player_count;
int players[NUM_THREADS];
pthread_t player_threads[NUM_THREADS];
pthread_mutex_t board_mutex = PTHREAD_MUTEX_INITIALIZER;

void init_board() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void take_turn(int player_num) {
    int row, col;
    printf("Player %d, enter your move (row, column): ", player_num);
    scanf("%d %d", &row, &col);

    pthread_mutex_lock(&board_mutex);
    if (board[row][col] == 0) {
        board[row][col] = player_num;
        turn++;
    } else {
        printf("Invalid move, try again.\n");
    }
    pthread_mutex_unlock(&board_mutex);
}

void* play_game(void* arg) {
    int player_num = *(int*) arg;
    char name[20];
    printf("Player %d, enter your name: ", player_num);
    scanf("%s", name);
    players[player_num] = player_num;
    printf("Welcome, %s!\n", name);

    while (turn < NUM_ROWS * NUM_COLS) {
        take_turn(player_num);
        print_board();
        sleep(1);
    }

    return NULL;
}

int main() {
    init_board();

    for (int i = 0; i < NUM_THREADS; i++) {
        player_count++;
        players[i] = player_count;
        pthread_create(&player_threads[i], NULL, play_game, &players[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    return 0;
}