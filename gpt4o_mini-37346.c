//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y;
} Paddle;

void initialize_game(Ball *ball, Paddle *player, Paddle *ai);
void draw_game(Ball ball, Paddle player, Paddle ai);
void update_ball(Ball *ball, Paddle *player, Paddle *ai);
void move_paddle(Paddle *paddle, int dy);
int kbhit(void);
int getch(void);
void game_loop(Ball *ball, Paddle *player, Paddle *ai);

int main() {
    Ball ball;
    Paddle player = {.y = HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {.y = HEIGHT / 2 - PADDLE_HEIGHT / 2};

    initialize_game(&ball, &player, &ai);
    game_loop(&ball, &player, &ai);

    return 0;
}

void initialize_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void draw_game(Ball ball, Paddle player, Paddle ai) {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball.x && y == ball.y) {
                printf("%c", BALL_CHAR);
            } else if (x == 1 && y >= player.y && y < player.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (x == WIDTH - 2 && y >= ai.y && y < ai.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    // Ball's movement logic and AI reaction to the ball
    if (ball->x <= 2) {
        if (ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
            ball->x += 1; // Hit the player's paddle
        } else {
            ball->x = WIDTH / 2; // Reset ball
            ball->y = HEIGHT / 2;
        }
    } else if (ball->x >= WIDTH - 3) {
        if (ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
            ball->x -= 1; // Hit the AI's paddle
        } else {
            ball->x = WIDTH / 2; // Reset ball
            ball->y = HEIGHT / 2;
        }
    } else {
        ball->x += (ball->x % 2) ? 1 : -1; // Move the ball left/right
    }

    // AI moves to follow the ball
    if (ball->y < ai->y) {
        move_paddle(ai, -1);
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        move_paddle(ai, 1);
    }
}

void move_paddle(Paddle *paddle, int dy) {
    if ((paddle->y + dy >= 0) && (paddle->y + dy <= HEIGHT - PADDLE_HEIGHT)) {
        paddle->y += dy;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if (c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

int getch(void) {
    return getchar();
}

void game_loop(Ball *ball, Paddle *player, Paddle *ai) {
    while (1) {
        draw_game(*ball, *player, *ai);
        update_ball(ball, player, ai);
        if (kbhit()) {
            int ch = getch();
            if (ch == 'q') break; // Exit the game
            if (ch == 'w') move_paddle(player, -1); // Move up
            if (ch == 's') move_paddle(player, 1); // Move down
        }
        usleep(100000); // Slow down the loop
    }
}