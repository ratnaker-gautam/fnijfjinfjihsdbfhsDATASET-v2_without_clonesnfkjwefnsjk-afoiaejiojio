//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: medieval
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL 'O'
#define PADDLE '|'
#define WALL '-'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

void initialize_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->x = 1;
    player->y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ai->x = WIDTH - 2;
    ai->y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    player->score = 0;
    ai->score = 0;
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();

    // Draw the paddles and ball
    mvaddch(ball->y, ball->x, BALL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player->y + i, player->x, PADDLE);
        mvaddch(ai->y + i, ai->x, PADDLE);
    }

    // Draw the scores
    mvprintw(0, WIDTH / 2 - 3, "Player: %d", player->score);
    mvprintw(0, WIDTH / 2 + 5, "AI: %d", ai->score);
    
    refresh();
}

void update_ai(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 0 ? ai->y - 1 : 0;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y = ai->y < HEIGHT - PADDLE_HEIGHT ? ai->y + 1 : HEIGHT - PADDLE_HEIGHT;
    }
}

void game_over(Paddle *player, Paddle *ai) {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 10, "Final Score - Player: %d, AI: %d", player->score, ai->score);
    refresh();
    sleep(2);
}

int main() {
    Ball ball;
    Paddle player, ai;
    int dx = 1, dy = 1, key;

    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    srand(time(NULL));

    initialize_game(&ball, &player, &ai);

    while (1) {
        draw(&ball, &player, &ai);

        // Check for user input to move the paddle
        key = getch();
        if (key == 'w' && player.y > 0) {
            player.y--;
        } else if (key == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        } else if (key == 'q') {
            break; // Quit the game
        }

        // Update ball position
        ball.x += dx;
        ball.y += dy;

        // Collision with top/bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            dy *= -1; // Reverse direction
        }

        // Collision with paddles
        if ((ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) ||
            (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
            dx *= -1; // Reverse direction
        }

        // Scoring
        if (ball.x < 0) {
            ai.score++;
            initialize_game(&ball, &player, &ai);
        } else if (ball.x > WIDTH) {
            player.score++;
            initialize_game(&ball, &player, &ai);
        }

        // Update AI paddle
        update_ai(&ball, &ai);

        usleep(100000); // Control the speed of the game
    }

    game_over(&player, &ai);
    endwin();

    return 0;
}