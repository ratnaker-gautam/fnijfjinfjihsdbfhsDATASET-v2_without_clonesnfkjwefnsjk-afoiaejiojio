//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_HEIGHT 3
#define BALL_SYM 'O'
#define PADDLE_SYM '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int height;
} Paddle;

void draw_borders();
void draw_ball(Ball ball);
void draw_paddle(Paddle paddle);
void clear_paddle(Paddle paddle);
void update_ball(Ball *ball, Paddle player, Paddle opponent);
void move_paddle(Paddle *paddle, int dir);

int main() {
    initscr();               // Start ncurses mode
    noecho();                // Don't print user input
    curs_set(FALSE);        // Hide the cursor
    keypad(stdscr, TRUE);   // Enable keypad input
    srand(time(NULL));      // Seed for randomness

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_HEIGHT};
    Paddle opponent = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_HEIGHT};

    int direction_y = 1;    // Initial direction of ball in y-axis
    int direction_x = 1;    // Initial direction of ball in x-axis
    int ch;

    while (1) {
        clear();
        draw_borders();
        draw_ball(ball);
        draw_paddle(player);
        draw_paddle(opponent);
        refresh();

        ball.x += direction_x;
        ball.y += direction_y;

        if (ball.y <= 1 || ball.y >= HEIGHT - 1) {
            direction_y *= -1; // Bounce off the top or bottom
        }

        if (ball.x <= 2 && ball.y >= player.y && ball.y < player.y + player.height) {
            direction_x *= -1; // Bounce off player's paddle
        } else if (ball.x >= WIDTH - 3 && ball.y >= opponent.y && ball.y < opponent.y + opponent.height) {
            direction_x *= -1; // Bounce off opponent's paddle
        }

        if (ball.x < 1 || ball.x > WIDTH) {
            // Reset ball position
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            direction_x = (rand() % 2 == 0) ? 1 : -1; // Change direction randomly
            direction_y = (rand() % 2 == 0) ? 1 : -1;
        }

        // AI movement for opponent
        if (ball.y < opponent.y) {
            move_paddle(&opponent, -1); // Move up
        } else if (ball.y > opponent.y + opponent.height - 1) {
            move_paddle(&opponent, 1); // Move down
        }

        // User control for player paddle
        ch = getch();
        switch(ch) {
            case 'w':
            case 'W':
                move_paddle(&player, -1);
                break;
            case 's':
            case 'S':
                move_paddle(&player, 1);
                break;
            case 'q':
                goto end; // Quit game
        }

        napms(100); // Delay for a smoother game
    }
end:
    endwin(); // End ncurses mode
    return 0;
}

void draw_borders() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');            // Draw top border
        mvaddch(HEIGHT, i, '-');      // Draw bottom border
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvaddch(i, 0, '|');           // Left border
        mvaddch(i, WIDTH - 1, '|');  // Right border
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_SYM);
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < paddle.height; i++) {
        mvaddch(paddle.y + i, paddle.x, PADDLE_SYM);
    }
}

void clear_paddle(Paddle paddle) {
    for (int i = 0; i < paddle.height; i++) {
        mvaddch(paddle.y + i, paddle.x, ' ');
    }
}

void update_ball(Ball *ball, Paddle player, Paddle opponent) {
    if (ball->y <= 1 || ball->y >= HEIGHT - 1) {
        ball->y = -ball->y; // Bounce off the top or bottom
    }
    
    if (ball->x <= player.x + 1 && ball->y >= player.y && ball->y < player.y + player.height) {
        ball->x = -ball->x; // Bounce off player's paddle
    } else if (ball->x >= opponent.x - 1 && ball->y >= opponent.y && ball->y < opponent.y + opponent.height) {
        ball->x = -ball->x; // Bounce off opponent's paddle
    }

    if (ball->x < 1 || ball->x > WIDTH - 2) {
        ball->x = WIDTH / 2; // Reset ball position
        ball->y = HEIGHT / 2; // Reset ball position
    }
}

void move_paddle(Paddle *paddle, int dir) {
    if (dir == 1 && paddle->y + paddle->height < HEIGHT - 1) {
        paddle->y++; // Move down
    } else if (dir == -1 && paddle->y > 1) {
        paddle->y--; // Move up
    }
}