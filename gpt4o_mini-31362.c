//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multi-threaded
#include <ncurses.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int ball_x;
    int ball_y;
    int ball_vel_x;
    int ball_vel_y;
    int player_y;
    int ai_y;
    int score_player;
    int score_ai;
} GameState;

GameState game;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *input_thread(void *arg) {
    while (1) {
        char ch = getch();
        pthread_mutex_lock(&mutex);
        if (ch == 'w' && game.player_y > 0) {
            game.player_y--;
        } else if (ch == 's' && game.player_y < HEIGHT - PADDLE_HEIGHT) {
            game.player_y++;
        } else if (ch == 'q') {
            endwin();
            exit(0);
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *ai_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (game.ball_y > game.ai_y && game.ai_y < HEIGHT - PADDLE_HEIGHT) {
            game.ai_y++;
        } else if (game.ball_y < game.ai_y) {
            game.ai_y--;
        }
        pthread_mutex_unlock(&mutex);
        usleep(50000); // sleep for 50ms
    }
    return NULL;
}

void *game_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        game.ball_x += game.ball_vel_x;
        game.ball_y += game.ball_vel_y;

        // Ball collision with top and bottom
        if (game.ball_y <= 0 || game.ball_y >= HEIGHT - 1) {
            game.ball_vel_y = -game.ball_vel_y; // reverse vertical direction
        }

        // Ball collision with paddles
        if (game.ball_x == 1 && game.ball_y >= game.player_y && game.ball_y < game.player_y + PADDLE_HEIGHT) {
            game.ball_vel_x = -game.ball_vel_x; // reverse horizontal direction
        } else if (game.ball_x == WIDTH - 2 && game.ball_y >= game.ai_y && game.ball_y < game.ai_y + PADDLE_HEIGHT) {
            game.ball_vel_x = -game.ball_vel_x; // reverse horizontal direction
        }

        // Score update
        if (game.ball_x <= 0) {
            game.score_ai++;
            game.ball_x = WIDTH / 2;
            game.ball_y = HEIGHT / 2;
        } else if (game.ball_x >= WIDTH) {
            game.score_player++;
            game.ball_x = WIDTH / 2;
            game.ball_y = HEIGHT / 2;
        }

        pthread_mutex_unlock(&mutex);
        usleep(50000); // sleep for 50ms
    }
    return NULL;
}

void draw() {
    clear();
    
    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(game.player_y + i , 0, "%c", PADDLE_SYMBOL);
        mvprintw(game.ai_y + i , WIDTH - 1, "%c", PADDLE_SYMBOL);
    }

    // Draw ball
    mvprintw(game.ball_y, game.ball_x, "%c", BALL_SYMBOL);
    
    // Draw scores
    mvprintw(0, WIDTH / 2 - 5, "Player: %d AI: %d", game.score_player, game.score_ai);
    
    refresh();
}

int main() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    // Initialize game state
    game.ball_x = WIDTH / 2;
    game.ball_y = HEIGHT / 2;
    game.ball_vel_x = 1; // Move right
    game.ball_vel_y = 1; // Move down
    game.player_y = HEIGHT / 2;
    game.ai_y = HEIGHT / 2;
    game.score_player = 0;
    game.score_ai = 0;

    pthread_t input_tid, ai_tid, game_tid;
    pthread_create(&input_tid, NULL, input_thread, NULL);
    pthread_create(&ai_tid, NULL, ai_thread, NULL);
    pthread_create(&game_tid, NULL, game_thread, NULL);

    while (1) {
        draw();
        usleep(50000); // Re-draw every 50ms
    }

    pthread_join(input_tid, NULL);
    pthread_join(ai_tid, NULL);
    pthread_join(game_tid, NULL);

    endwin();
    return 0;
}