//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

typedef struct {
    int ball_x;
    int ball_y;
    int ball_dx;
    int ball_dy;
    int player_y;
    int ai_y;
} GameState;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_game(GameState *game) {
    clear_screen();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 && y >= game->player_y && y < game->player_y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else if (x == WIDTH - 1 && y >= game->ai_y && y < game->ai_y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else if (x == game->ball_x && y == game->ball_y) {
                printf("%c", BALL_SYMBOL);
            } else {
                printf("%c", EMPTY_SPACE);
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void *ai_control(void *arg) {
    GameState *game = (GameState *)arg;
    
    while (1) {
        if (game->ball_y < game->ai_y) {
            game->ai_y = (game->ai_y > 0) ? game->ai_y - 1 : 0;
        } else if (game->ball_y >= game->ai_y + PADDLE_HEIGHT) {
            game->ai_y = (game->ai_y < HEIGHT - PADDLE_HEIGHT) ? game->ai_y + 1 : HEIGHT - PADDLE_HEIGHT;
        }
        usleep(100000);  // AI updates every 100 ms
    }
    
    return NULL;
}

void update_game(GameState *game) {
    game->ball_x += game->ball_dx;
    game->ball_y += game->ball_dy;

    // Ball collision with top and bottom walls
    if (game->ball_y <= 0 || game->ball_y >= HEIGHT - 1) {
        game->ball_dy = -game->ball_dy;
    }

    // Ball collision with paddles
    if (game->ball_x == 0 && game->ball_y >= game->player_y && game->ball_y < game->player_y + PADDLE_HEIGHT) {
        game->ball_dx = -game->ball_dx;
    } else if (game->ball_x == WIDTH - 1 && game->ball_y >= game->ai_y && game->ball_y < game->ai_y + PADDLE_HEIGHT) {
        game->ball_dx = -game->ball_dx;
    }

    // Ball goes out of bounds
    if (game->ball_x <= 0 || game->ball_x >= WIDTH - 1) {
        game->ball_x = WIDTH / 2;
        game->ball_y = HEIGHT / 2;
        game->ball_dx = (game->ball_dx == 1) ? -1 : 1;
        game->ball_dy = (game->ball_dy == 1) ? -1 : 1;
    }
}

void control_player(GameState *game) {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && game->player_y > 0) {
            game->player_y--;
        } else if (c == 's' && game->player_y < HEIGHT - PADDLE_HEIGHT) {
            game->player_y++;
        } else if (c == 'q') {
            exit(0);  // Quit game
        }
    }
}

int main() {
    GameState game;
    game.ball_x = WIDTH / 2;
    game.ball_y = HEIGHT / 2;
    game.ball_dx = 1;
    game.ball_dy = 1;
    game.player_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    game.ai_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    pthread_t ai_thread;
    pthread_create(&ai_thread, NULL, ai_control, (void *)&game);

    while (1) {
        control_player(&game);
        update_game(&game);
        draw_game(&game);
        usleep(100000);  // Game loop runs every 100 ms
    }

    return 0;
}