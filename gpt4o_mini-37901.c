//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <ncurses.h>

#define WIDTH 80
#define HEIGHT 20
#define PADDLE_SIZE 3
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int paddle_pos;
} Player;

Player romeo;
Player juliet; // AI opponent
Ball ball;

// Function prototypes
void draw();
void init();
void update();
void ai_move();
void game_over();

int main() {
    init();
    while (1) {
        draw();
        update();
        usleep(100000); // Delay for movement speed

        if (ball.x >= WIDTH || ball.x < 0) {
            game_over();
            break;
        }
    }
    
    endwin(); 
    return 0;
}

void init() {
    // Initialize ncurses mode
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input

    // Initial positions
    romeo.paddle_pos = HEIGHT / 2 - PADDLE_SIZE / 2;
    juliet.paddle_pos = HEIGHT / 2 - PADDLE_SIZE / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
}

void draw() {
    clear(); // Clear the screen

    // Draw the paddles and ball
    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(romeo.paddle_pos + i, 1, "#");
        mvprintw(juliet.paddle_pos + i, WIDTH - 2, "#");
    }
    
    mvprintw(ball.y, ball.x, "O");
    refresh(); // Refresh the screen
}

void update() {
    int ch = getch(); // Check for user input
    if (ch == 'q') {
        endwin();
        exit(0);
    } else if (ch == KEY_UP && romeo.paddle_pos > 0) {
        romeo.paddle_pos--;
    } else if (ch == KEY_DOWN && romeo.paddle_pos < HEIGHT - PADDLE_SIZE) {
        romeo.paddle_pos++;
    }

    // AI movement
    ai_move();

    // Ball movement
    ball.x += BALL_SPEED;

    // Ball collision with paddles
    if (ball.x == 1 && ball.y >= romeo.paddle_pos && ball.y < romeo.paddle_pos + PADDLE_SIZE) {
        ball.x = 1; // Reset ball to paddle
        ball.y += (rand() % 3) - 1; // Slight random angle
    } else if (ball.x == WIDTH - 2 && ball.y >= juliet.paddle_pos && ball.y < juliet.paddle_pos + PADDLE_SIZE) {
        ball.x = WIDTH - 2; // Reset ball to paddle
        ball.y += (rand() % 3) - 1; // Slight random angle
    }
    
    // Ball bounds check
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.x += BALL_SPEED; // Bounce off the wall
    }
}

void ai_move() {
    // Simple AI that follows the ball
    if (ball.y < juliet.paddle_pos) {
        if (juliet.paddle_pos > 0) {
            juliet.paddle_pos--;
        }
    } else if (ball.y >= juliet.paddle_pos + PADDLE_SIZE) {
        if (juliet.paddle_pos < HEIGHT - PADDLE_SIZE) {
            juliet.paddle_pos++;
        }
    }
}

void game_over() {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
    refresh();
    sleep(2);
}