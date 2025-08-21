//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

char field[HEIGHT][WIDTH];
int ball_x, ball_y, ball_dx, ball_dy;
int paddle1_y, paddle2_y;

void setup();
void draw();
void input();
void logic();
int kbhit();
char getch();

int main() {
    setup();
    while (1) {
        draw();
        input();
        logic();
        usleep(60000); // Control game speed
    }
    return 0;
}

void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1;  // Ball moving right
    ball_dy = 1;  // Ball moving down
    paddle1_y = HEIGHT / 2 - 1; // Player 1 Paddle
    paddle2_y = HEIGHT / 2 - 1; // Player 2 Paddle

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            field[i][j] = ' ';
}

void draw() {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1) {
                printf("|"); // Draw the walls
            } else if (i == ball_y && j == ball_x) {
                printf("O"); // Draw the ball
            } else if (j == 1 && (i >= paddle1_y && i <= paddle1_y + 2)) {
                printf("#"); // Draw Player 1 Paddle
            } else if (j == WIDTH - 2 && (i >= paddle2_y && i <= paddle2_y + 2)) {
                printf("#"); // Draw AI Paddle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Controls: W/S (Player 1), AI is on the right\n");
}

void input() {
    if (kbhit()) {
        char c = getch();
        if (c == 'w' && paddle1_y > 0) {
            paddle1_y--;
        } else if (c == 's' && paddle1_y < HEIGHT - 3) {
            paddle1_y++;
        }
    }
}

void logic() {
    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // AI Movement to follow the ball
    if (ball_x == WIDTH - 3) {
        if (ball_y < paddle2_y) {
            paddle2_y--;
        } else if (ball_y > paddle2_y + 2) {
            paddle2_y++;
        }
    }

    // Wall Collisions
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy = -ball_dy; // Reverse direction
    }

    // Paddle Collisions
    if (ball_x == 2 && ball_y >= paddle1_y && ball_y <= paddle1_y + 2) {
        ball_dx = -ball_dx; // Reverse ball direction
    } else if (ball_x == WIDTH - 3 && ball_y >= paddle2_y && ball_y <= paddle2_y + 2) {
        ball_dx = -ball_dx; // Reverse ball direction
    }

    // Scoring
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_x = WIDTH / 2; // Reset ball position
        ball_y = HEIGHT / 2;
        ball_dx = -ball_dx; // Change direction
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    if (read(STDIN_FILENO, &ch, 1) != 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return 0;
    } else {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        ungetc(ch, stdin);
        return 1;
    }
}

char getch() {
    char ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable buffered I/O and echoing
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}