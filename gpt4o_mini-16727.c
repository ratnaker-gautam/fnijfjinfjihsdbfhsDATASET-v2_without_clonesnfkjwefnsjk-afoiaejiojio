//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

char field[HEIGHT][WIDTH + 1];

int paddleA_y = HEIGHT / 2;
int paddleB_y = HEIGHT / 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT / 2;
int ball_dx = 1, ball_dy = 1;

// Function to configure terminal settings
void init_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to reset terminal settings
void reset_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to check for keyboard input
int kbhit() {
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

// Function to clear the field and set paddles and ball
void clear_field() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            field[y][x] = ' ';
        }
        field[y][WIDTH] = '\0';
    }
    field[paddleA_y][0] = '#'; // Paddle A
    field[paddleB_y][WIDTH - 1] = '#'; // Paddle B
    field[ball_y][ball_x] = 'O'; // Ball
}

// Function to display the game field and the score
void display() {
    clear_field();
    printf("\033[H\033[J"); // Clear the screen
    printf("Pong Game\n");
    printf("Controls: (W) Up, (S) Down, (Q) Quit\n");
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", field[y]);
    }
    printf("\n");
}

// Function to update ball position and check for collisions
void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with top and bottom walls
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Ball collision with paddles
    if (ball_x == 1 && ball_y == paddleA_y) {
        ball_dx *= -1;
    } else if (ball_x == WIDTH - 2 && ball_y == paddleB_y) {
        ball_dx *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ball_x < 0 || ball_x > WIDTH - 1) {
        ball_x = WIDTH / 2;
        ball_y = HEIGHT / 2;
    }
}

// Function to move AI paddle
void move_ai() {
    if (ball_y < paddleB_y) {
        paddleB_y--;
    } else if (ball_y > paddleB_y) {
        paddleB_y++;
    }

    // Keep AI paddle in bounds
    if (paddleB_y < 0) paddleB_y = 0;
    if (paddleB_y >= HEIGHT) paddleB_y = HEIGHT - 1;
}

// The main game loop
int main() {
    init_terminal();
    char command;

    while (1) {
        display();
        update_ball();
        move_ai();

        // Paddle movement for player
        if (kbhit()) {
            command = getchar();
            if (command == 'w' || command == 'W') {
                paddleA_y--;
            } else if (command == 's' || command == 'S') {
                paddleA_y++;
            } else if (command == 'q' || command == 'Q') {
                break;
            }
        }

        // Keep paddles in bounds
        if (paddleA_y < 0) paddleA_y = 0;
        if (paddleA_y >= HEIGHT) paddleA_y = HEIGHT - 1;

        usleep(100000); // Control the game speed
    }

    reset_terminal();
    return 0;
}