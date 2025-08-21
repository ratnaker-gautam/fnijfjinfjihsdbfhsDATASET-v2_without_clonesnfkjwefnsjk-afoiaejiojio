//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '#'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position ball;
    Position player_paddle;
    Position ai_paddle;
    int ball_dir_x, ball_dir_y;
} Game;

void initialize_game(Game *game) {
    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT / 2;
    game->ball_dir_x = 1;
    game->ball_dir_y = 1;
    game->player_paddle.x = 0;
    game->player_paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    game->ai_paddle.x = WIDTH - 1;
    game->ai_paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw_game(Game *game) {
    clear();
    mvprintw(game->ball.y, game->ball.x, "%c", BALL_SYMBOL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(game->player_paddle.y + i, game->player_paddle.x, "%c", PADDLE_SYMBOL);
        mvprintw(game->ai_paddle.y + i, game->ai_paddle.x, "%c", PADDLE_SYMBOL);
    }
    refresh();
}

void update_ball(Game *game) {
    game->ball.x += game->ball_dir_x;
    game->ball.y += game->ball_dir_y;

    if (game->ball.y <= 0 || game->ball.y >= HEIGHT - 1) {
        game->ball_dir_y = -game->ball_dir_y; // Bounce off top and bottom
    }

    if (game->ball.x <= game->player_paddle.x + PADDLE_WIDTH && 
        game->ball.y >= game->player_paddle.y && 
        game->ball.y < game->player_paddle.y + PADDLE_HEIGHT) {
        game->ball_dir_x = -game->ball_dir_x; // Bounce off player paddle
    }

    if (game->ball.x >= game->ai_paddle.x - PADDLE_WIDTH && 
        game->ball.y >= game->ai_paddle.y && 
        game->ball.y < game->ai_paddle.y + PADDLE_HEIGHT) {
        game->ball_dir_x = -game->ball_dir_x; // Bounce off AI paddle
    }

    if (game->ball.x < 0 || game->ball.x >= WIDTH) {
        initialize_game(game); // Reset the ball position if it goes out of bounds
    }
}

void update_ai(Game *game) {
    if (game->ai_paddle.y < game->ball.y) {
        game->ai_paddle.y++;
    } else if (game->ai_paddle.y + PADDLE_HEIGHT > game->ball.y) {
        game->ai_paddle.y--;
    }
    // Keep AI paddle within bounds
    if (game->ai_paddle.y < 0) game->ai_paddle.y = 0;
    if (game->ai_paddle.y > HEIGHT - PADDLE_HEIGHT) game->ai_paddle.y = HEIGHT - PADDLE_HEIGHT;
}

void move_player_paddle(Game *game, int direction) {
    game->player_paddle.y += direction;
    // Keep player paddle within bounds
    if (game->player_paddle.y < 0) game->player_paddle.y = 0;
    if (game->player_paddle.y > HEIGHT - PADDLE_HEIGHT) game->player_paddle.y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    Game game;
    int ch;

    initscr(); // Start ncurses mode
    noecho();  // Don't echo pressed keys
    cbreak();  // Line buffering disabled
    curs_set(0); // Hide cursor
    keypad(stdscr, TRUE); // Enable arrow keys

    initialize_game(&game);

    while (1) {
        draw_game(&game);
        update_ball(&game);
        update_ai(&game);

        ch = getch();
        switch (ch) {
            case KEY_UP:
                move_player_paddle(&game, -1);
                break;
            case KEY_DOWN:
                move_player_paddle(&game, 1);
                break;
            case 'q': // Quit the game
                endwin();
                return 0;
            default:
                break;
        }

        usleep(50000); // Control the speed of the game loop
    }

    endwin(); // End ncurses mode
    return 0;
}