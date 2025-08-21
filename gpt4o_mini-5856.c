//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4

// Define structures for Paddle and Ball
typedef struct {
    int x, y;
    int score;
} Paddle;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

// Initialize the game objects
void initGame(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1; // Player paddle left side
    player->y = HEIGHT / 2 - PADDLE_SIZE / 2;
    player->score = 0;

    ai->x = WIDTH - 2; // AI paddle right side
    ai->y = HEIGHT / 2 - PADDLE_SIZE / 2;
    ai->score = 0;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dirX = 1; // Move right initially
    ball->dirY = 1; // Move down initially
}

// Draw paddles and ball on screen
void draw(Paddle *player, Paddle *ai, Ball *ball) {
    clear();

    // Draw player paddle
    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(player->y + i, player->x, "#");
    }

    // Draw AI paddle
    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(ai->y + i, ai->x, "#");
    }

    // Draw ball
    mvprintw(ball->y, ball->x, "O");

    // Display scores
    mvprintw(0, WIDTH / 2 - 5, "Player: %d  AI: %d", player->score, ai->score);

    refresh();
}

// AI movement logic
void aiMove(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 0 ? ai->y - 1 : 0;
    } else if (ball->y > ai->y + PADDLE_SIZE - 1) {
        ai->y = ai->y < HEIGHT - PADDLE_SIZE ? ai->y + 1 : HEIGHT - PADDLE_SIZE;
    }
}

// Update ball position and check for collisions
void updateBall(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Check for top and bottom wall collisions
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dirY = -ball->dirY; // Reverse direction
    }

    // Check for paddle collisions
    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y <= player->y + PADDLE_SIZE - 1) {
        ball->dirX = 1; // Bounce off the player paddle
    } else if (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y <= ai->y + PADDLE_SIZE - 1) {
        ball->dirX = -1; // Bounce off the AI paddle
    } else if (ball->x <= 0) {
        ai->score++; // AI scores
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dirX = -1; // Reset ball direction
    } else if (ball->x >= WIDTH - 1) {
        player->score++; // Player scores
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dirX = 1; // Reset ball direction
    }
}

// Get user input for player paddle movement
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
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

void getInput(Paddle *player) {
    int ch;
    if (kbhit()) {
        ch = getchar();
        if (ch == 'w' && player->y > 0) {
            player->y--;
        } else if (ch == 's' && player->y < HEIGHT - PADDLE_SIZE) {
            player->y++;
        }
    }
}

// Main game loop
int main() {
    Paddle player, ai;
    Ball ball;

    initscr(); // Initialize ncurses
    noecho();   // Disable echoing of typed characters
    curs_set(0); // Hide cursor

    initGame(&player, &ai, &ball);
    
    while (1) {
        draw(&player, &ai, &ball);
        getInput(&player);
        aiMove(&ball, &ai);
        updateBall(&ball, &player, &ai);
        usleep(100000); // Control the speed of the game
    }

    endwin(); // End ncurses mode
    return 0;
}