//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: expert-level
#include <ncurses.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SIZE 1
#define WIN_HEIGHT 20
#define WIN_WIDTH 40

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, '|');
    }
}

void erase_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, ' ');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, 'O');
}

void erase_ball(Ball ball) {
    mvaddch(ball.y, ball.x, ' ');
}

void initialize_game(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x = WIN_WIDTH / 2;
    ball->y = WIN_HEIGHT / 2;
    player->x = 1; // Player paddle starts at column 1
    player->y = WIN_HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center vertically
    opponent->x = WIN_WIDTH - 2; // Opponent paddle starts at the last column
    opponent->y = WIN_HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center vertically
}

void move_ball(Ball *ball, int *ball_dx, int *ball_dy) {
    ball->x += *ball_dx;
    ball->y += *ball_dy;

    // Ball bounces off top and bottom
    if (ball->y <= 0 || ball->y >= WIN_HEIGHT - 1) {
        *ball_dy = -(*ball_dy);
    }
}

void update_opponent_paddle(Ball ball, Paddle *opponent) {
    if (ball.y < opponent->y) {
        opponent->y--;
    } else if (ball.y > opponent->y + PADDLE_HEIGHT - 1) {
        opponent->y++;
    }

    // Ensure the opponent paddle stays within bounds
    if (opponent->y < 0) {
        opponent->y = 0;
    }
    if (opponent->y > WIN_HEIGHT - PADDLE_HEIGHT) {
        opponent->y = WIN_HEIGHT - PADDLE_HEIGHT;
    }
}

int main() {
    Ball ball;
    Paddle player, opponent;
    int ball_dx = 1, ball_dy = 1;
    char input;

    initscr(); // Start ncurses mode
    noecho(); // Don't echo to the terminal
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0); // Hide the cursor

    initialize_game(&ball, &player, &opponent);

    while (1) {
        erase_ball(ball);
        erase_paddle(player);
        erase_paddle(opponent);
        
        move_ball(&ball, &ball_dx, &ball_dy);
        update_opponent_paddle(ball, &opponent);

        // Collision detection with paddles
        if (ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball_dx = 1; // Ball goes right
        } else if (ball.x == opponent.x && ball.y >= opponent.y && ball.y < opponent.y + PADDLE_HEIGHT) {
            ball_dx = -1; // Ball goes left
        }

        // Draw updated positions
        draw_ball(ball);
        draw_paddle(player);
        draw_paddle(opponent);

        refresh();

        // Check for user input
        timeout(30); // Wait for input with timeout
        input = getch();
        if (input == 'q') {
            break; // Quit the game
        }
        if (input == 'w' && player.y > 0) {
            player.y--; // Move paddle up
        }
        if (input == 's' && player.y < WIN_HEIGHT - PADDLE_HEIGHT) {
            player.y++; // Move paddle down
        }
    }

    endwin(); // End ncurses mode
    return 0;
}