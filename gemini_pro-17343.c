//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define BOARD_SIZE 8
#define NUM_THREADS 4

typedef struct {
    int player;
    int x;
    int y;
} move_t;

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int current_player;
    pthread_mutex_t lock;
} game_state_t;

game_state_t game_state;

void init_game() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game_state.board[i][j] = 0;
        }
    }
    game_state.current_player = 1;
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", game_state.board[i][j]);
        }
        printf("\n");
    }
}

int valid_move(move_t move) {
    int x = move.x;
    int y = move.y;
    int player = move.player;

    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return 0;
    }

    if (game_state.board[x][y] != 0) {
        return 0;
    }

    if (player == 1) {
        if (x == 0) {
            return 1;
        } else if (x == 1 && (y == 1 || y == 3 || y == 5 || y == 7)) {
            return 1;
        }
    } else {
        if (x == BOARD_SIZE - 1) {
            return 1;
        } else if (x == BOARD_SIZE - 2 && (y == 0 || y == 2 || y == 4 || y == 6)) {
            return 1;
        }
    }

    return 0;
}

void make_move(move_t move) {
    int x = move.x;
    int y = move.y;
    int player = move.player;

    game_state.board[x][y] = player;
}

int check_for_winner() {
    int player1_pieces = 0;
    int player2_pieces = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game_state.board[i][j] == 1) {
                player1_pieces++;
            } else if (game_state.board[i][j] == 2) {
                player2_pieces++;
            }
        }
    }

    if (player1_pieces == 0) {
        return 2;
    } else if (player2_pieces == 0) {
        return 1;
    }

    return 0;
}

void *thread_function(void *args) {
    while (1) {
        pthread_mutex_lock(&game_state.lock);

        int player = game_state.current_player;

        printf("Player %d's turn:\n", player);
        print_board();

        int x, y;
        do {
            printf("Enter move (x, y): ");
            scanf("%d %d", &x, &y);
        } while (!valid_move((move_t){player, x, y}));

        make_move((move_t){player, x, y});

        int winner = check_for_winner();
        if (winner != 0) {
            printf("Player %d wins!\n", winner);
            break;
        }

        game_state.current_player = 3 - player;

        pthread_mutex_unlock(&game_state.lock);
    }

    return NULL;
}

int main() {
    init_game();

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}