//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int vertSpeed, horzSpeed;
} Ball;

typedef struct {
    int x, y;
    int height;
} Paddle;

void init();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void update(Ball *ball, Paddle *player, Paddle *ai);
void gameLoop(Ball *ball, Paddle *player, Paddle *ai);
void end();

int main() {
    init();

    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_HEIGHT};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_HEIGHT};
    Ball ball = {WIDTH / 2, HEIGHT / 2, BALL_SPEED, BALL_SPEED};

    gameLoop(&ball, &player, &ai);

    end();
    return 0;
}

void init() {
    initscr();              // Initialize the window
    cbreak();               // Disable line buffering
    noecho();               // Don't echo key presses
    keypad(stdscr, TRUE);   // Enable special keys capture
    nodelay(stdscr, TRUE);  // Don't block on getch()
    curs_set(0);            // Hide the cursor
    srand(time(0));        // Seed the random generator
    timeout(50);            // Set timeout for getch()
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();               // Clear the screen

    // Draw Paddle for Player
    for (int i = 0; i < player->height; i++) {
        mvprintw(player->y + i, player->x, "█");
    }
    
    // Draw Paddle for AI
    for (int i = 0; i < ai->height; i++) {
        mvprintw(ai->y + i, ai->x, "█");
    }

    // Draw the Ball
    mvprintw(ball->y, ball->x, "●");

    refresh();            // Refresh the screen to show changes
}

void moveAi(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 0 ? ai->y - 1 : 0;
    } else if (ball->y > ai->y + ai->height - 1) {
        ai->y = ai->y < HEIGHT - ai->height ? ai->y + 1 : HEIGHT - ai->height;
    }
}

void update(Ball *ball, Paddle *player, Paddle *ai) {
    // Move ball
    ball->x += ball->horzSpeed;
    ball->y += ball->vertSpeed;

    // Ball collision with top and bottom boundaries
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->vertSpeed = -ball->vertSpeed; // Reverse vertical direction
    }

    // Ball collision with paddles
    if ((ball->x == player->x + 1 && ball->y >= player->y && ball->y <= player->y + player->height - 1) ||
        (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y <= ai->y + ai->height - 1)) {
        ball->horzSpeed = -ball->horzSpeed; // Reverse horizontal direction
    }

    // Ball goes out of bounds
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->vertSpeed = BALL_SPEED * (rand() % 2 == 0 ? 1 : -1);
        ball->horzSpeed = BALL_SPEED * (rand() % 2 == 0 ? 1 : -1);
    }
}

void gameLoop(Ball *ball, Paddle *player, Paddle *ai) {
    int ch;
    while (1) {
        ch = getch();
        if (ch == 'q') break; // Exit the game on 'q'

        // Control player paddle
        if (ch == KEY_UP && player->y > 0) {
            player->y--;
        } else if (ch == KEY_DOWN && player->y < HEIGHT - player->height) {
            player->y++;
        }

        moveAi(ai, ball);
        update(ball, player, ai);
        draw(ball, player, ai);

        usleep(10000); // Control the speed of the game
    }
}

void end() {
    endwin(); // End ncurses mode
}