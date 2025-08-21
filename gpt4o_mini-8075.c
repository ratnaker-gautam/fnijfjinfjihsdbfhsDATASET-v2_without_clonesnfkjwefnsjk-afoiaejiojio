//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: systematic
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define PADDLE_SPEED 1
#define BALL_SPEED_X 1
#define BALL_SPEED_Y 1
#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initGame(WINDOW **win, Ball *ball, Paddle *player, Paddle *opponent) {
    initscr();
    noecho();
    curs_set(FALSE);
    *win = newwin(HEIGHT, WIDTH, 0, 0);
    keypad(*win, TRUE);
    box(*win, 0, 0);
    
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    
    player->x = WIDTH - 2;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    opponent->x = 1;
    opponent->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(WINDOW *win, Ball *ball, Paddle *player, Paddle *opponent) {
    werase(win);
    box(win, 0, 0);
    
    mvwprintw(win, ball->y, ball->x, "O");
    
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwprintw(win, opponent->y + i, opponent->x, "|");
        mvwprintw(win, player->y + i, player->x, "|");
    }
    
    wrefresh(win);
}

void moveBall(Ball *ball, int *ballDirX, int *ballDirY) {
    ball->x += *ballDirX;
    ball->y += *ballDirY;

    if (ball->y <= 1 || ball->y >= HEIGHT - 2) {
        *ballDirY *= -1; // Reverse vertical direction
    }
}

void moveOpponent(Paddle *opponent, Ball *ball) {
    if (ball->y < opponent->y + PADDLE_HEIGHT / 2) {
        opponent->y -= PADDLE_SPEED;
    } else if (ball->y > opponent->y + PADDLE_HEIGHT / 2 + PADDLE_HEIGHT - 1) {
        opponent->y += PADDLE_SPEED;
    }
    
    // Keep opponent within window bounds
    if (opponent->y < 1) {
        opponent->y = 1;
    } else if (opponent->y > HEIGHT - PADDLE_HEIGHT - 1) {
        opponent->y = HEIGHT - PADDLE_HEIGHT - 1;
    }
}

void checkCollision(Ball *ball, Paddle *player, Paddle *opponent, int *ballDirX) {
    if (ball->x == player->x && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        *ballDirX *= -1; // Hit player paddle
    } else if (ball->x == opponent->x + 1 && ball->y >= opponent->y && ball->y < opponent->y + PADDLE_HEIGHT) {
        *ballDirX *= -1; // Hit opponent paddle
    }
}

int main() {
    WINDOW *win;
    Ball ball;
    Paddle player, opponent;
    int ballDirX = BALL_SPEED_X;
    int ballDirY = BALL_SPEED_Y;

    initGame(&win, &ball, &player, &opponent);

    while (1) {
        draw(win, &ball, &player, &opponent);
        moveBall(&ball, &ballDirX, &ballDirY);
        moveOpponent(&opponent, &ball);
        checkCollision(&ball, &player, &opponent, &ballDirX);
        
        int ch = wgetch(win);
        if (ch == 'q') {
            break; // Quit
        } else if (ch == 'w' && player.y > 1) {
            player.y -= PADDLE_SPEED; // Move up
        } else if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT - 1) {
            player.y += PADDLE_SPEED; // Move down
        }

        usleep(50000); // Control game speed
    }

    delwin(win);
    endwin();
    return 0;
}