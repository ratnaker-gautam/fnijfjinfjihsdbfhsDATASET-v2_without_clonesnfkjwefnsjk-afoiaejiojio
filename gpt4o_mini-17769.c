//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 5
#define NUM_BRICKS 6

char paddle[PADDLE_WIDTH];
char ball = 'O';
int ball_x, ball_y;
int ball_dir_x = 1, ball_dir_y = -1;
int bricks[NUM_BRICKS][3];  // Each brick has x, y, and alive status

void setup() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        paddle[i] = '-';
    }

    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i][0] = i * (BRICK_WIDTH + 1); // x position
        bricks[i][1] = 2;                      // y position
        bricks[i][2] = 1;                      // alive status
    }
}

void draw() {
    system("clear");  // Clear the terminal

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1) {
                printf("%s", paddle);
                x += PADDLE_WIDTH - 1;  // Skip paddle width
            } else if (y == ball_y && x == ball_x) {
                printf("%c", ball);
            } else {
                int brick_found = 0;
                for (int i = 0; i < NUM_BRICKS; i++) {
                    if (bricks[i][2] == 1 && bricks[i][0] <= x && bricks[i][0] + BRICK_WIDTH > x && bricks[i][1] == y) {
                        printf("X");  // Draw brick
                        brick_found = 1;
                        break;
                    }
                }
                if (!brick_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int result;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    result = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (result < 0) {
        return 0;
    } else {
        ungetc(ch, stdin);
        return 1;
    }
}

void update_paddle(int direction) {
    // Control paddle
    static int paddle_position = WIDTH / 2 - PADDLE_WIDTH / 2;

    if (direction == -1 && paddle_position > 0) {
        paddle_position--;
    } else if (direction == 1 && paddle_position < WIDTH - PADDLE_WIDTH) {
        paddle_position++;
    }

    for (int i = 0; i < PADDLE_WIDTH; i++) {
        paddle[i] = ' ';
    }
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        paddle[i] = '-';
    }
}

void update_ball() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x = -ball_dir_x;  // Bounce off the walls
    }
    if (ball_y <= 0) {
        ball_dir_y = -ball_dir_y;  // Bounce off the ceiling
    }
    if (ball_y >= HEIGHT - 1) {
        printf("Game Over!\n");
        exit(0);
    }

    // Check paddle collision
    if (ball_y == HEIGHT - 1 && ball_x >= paddle[0] && ball_x < paddle[PADDLE_WIDTH - 1]) {
        ball_dir_y = -ball_dir_y;  // Bounce up
    }

    // Check brick collision
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i][2] == 1 && ball_y == bricks[i][1] && ball_x >= bricks[i][0] && ball_x < bricks[i][0] + BRICK_WIDTH) {
            bricks[i][2] = 0;  // Brick destroyed
            ball_dir_y = -ball_dir_y;  // Bounce up
            break;
        }
    }
}

int main() {
    setup();
    while (1) {
        draw();
        usleep(50000);  // Set speed of the game

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                update_paddle(-1);  // Move left
            } else if (ch == 'd') {
                update_paddle(1);   // Move right
            } else if (ch == 'q') {
                printf("Thanks for playing!\n");
                break;  // Exit the game
            }
        }

        update_ball();
    }
    return 0;
}