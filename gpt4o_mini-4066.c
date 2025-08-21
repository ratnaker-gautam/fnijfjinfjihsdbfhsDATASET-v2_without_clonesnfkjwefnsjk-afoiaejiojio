//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: detailed
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIN_HEIGHT 20
#define WIN_WIDTH 40
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '#'
#define PLAYER_PAD_SIZE 3
#define AI_PAD_SIZE 3

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y;
} Paddle;

void init_game(WINDOW **win);
void draw_ball(WINDOW *win, Ball ball);
void draw_paddle(WINDOW *win, Paddle paddle, int is_player);
void update_ball_position(Ball *ball, Paddle player, Paddle ai);
int check_collision(Ball *ball, Paddle paddle);
void move_ai_paddle(Ball ball, Paddle *ai_paddle);

int main() {
    WINDOW *win;
    Paddle player_paddle, ai_paddle;
    Ball ball;
    
    srand(time(0));
    init_game(&win);
    
    // Initialize positions
    player_paddle.y = WIN_HEIGHT / 2 - PLAYER_PAD_SIZE / 2;
    ai_paddle.y = WIN_HEIGHT / 2 - AI_PAD_SIZE / 2;
    ball.x = WIN_WIDTH / 2;
    ball.y = WIN_HEIGHT / 2;
    
    int ball_direction_x = 1; // Ball moves to the right
    int ball_direction_y = 1; // Ball moves down
    
    while (1) {
        clear();
        
        draw_ball(win, ball);
        draw_paddle(win, player_paddle, 1);
        draw_paddle(win, ai_paddle, 0);
        
        // Update positions
        ball.x += ball_direction_x;
        ball.y += ball_direction_y;

        // Check for collisions with paddles
        if (check_collision(&ball, player_paddle) || check_collision(&ball, ai_paddle)) {
            ball_direction_x *= -1; // Change ball direction
        }

        // Check for wall collisions
        if (ball.y <= 1 || ball.y >= WIN_HEIGHT - 1) {
            ball_direction_y *= -1; // Bounce off wall
        }
        
        move_ai_paddle(ball, &ai_paddle); // Move AI paddle
        
        // Check for scoring
        if (ball.x <= 0 || ball.x >= WIN_WIDTH) {
            // Reset ball position
            ball.x = WIN_WIDTH / 2;
            ball.y = WIN_HEIGHT / 2;
            ball_direction_x = 1; // Reset to moving right
            ball_direction_y = 1; // Reset upward
        }

        wrefresh(win);
        usleep(100000);
        
        // Get user input
        int ch = getch();
        switch (ch) {
            case 'w':
                if (player_paddle.y > 1) {
                    player_paddle.y--;
                }
                break;
            case 's':
                if (player_paddle.y < WIN_HEIGHT - PLAYER_PAD_SIZE - 1) {
                    player_paddle.y++;
                }
                break;
            case 'q':
                delwin(win);
                endwin();
                return 0; // Exit game on 'q'
        }
    }
    
    delwin(win);
    endwin();
    return 0;
}

void init_game(WINDOW **win) {
    initscr(); // Start ncurses mode
    cbreak(); // Disable line buffering
    noecho(); // Don't show input characters
    keypad(stdscr, TRUE); // Enable arrow keys
    curs_set(0); // Hide cursor
    *win = newwin(WIN_HEIGHT, WIN_WIDTH, 0, 0); // Create a new window
    box(*win, 0, 0); // Draw the border
}

void draw_ball(WINDOW *win, Ball ball) {
    mvwaddch(win, ball.y, ball.x, BALL_SYMBOL);
}

void draw_paddle(WINDOW *win, Paddle paddle, int is_player) {
    for (int i = 0; i < (is_player ? PLAYER_PAD_SIZE : AI_PAD_SIZE); i++) {
        mvwaddch(win, paddle.y + i, 1, PADDLE_SYMBOL);
    }
}

void update_ball_position(Ball *ball, Paddle player, Paddle ai) {
    // Logic to update the ball position as per the rules
}

int check_collision(Ball *ball, Paddle paddle) {
    return ball->x <= 1 && ball->y >= paddle.y && ball->y <= paddle.y + (paddle.y == PLAYER_PAD_SIZE ? PLAYER_PAD_SIZE : AI_PAD_SIZE - 1);
}

void move_ai_paddle(Ball ball, Paddle *ai_paddle) {
    if (ball.y < ai_paddle->y) {
        if (ai_paddle->y > 1) ai_paddle->y--; // Move up
    } else if (ball.y > ai_paddle->y + AI_PAD_SIZE - 1) {
        if (ai_paddle->y < WIN_HEIGHT - AI_PAD_SIZE - 1) ai_paddle->y++; // Move down
    }
}