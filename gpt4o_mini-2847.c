//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

char field[HEIGHT][WIDTH];
int ball_x, ball_y, ball_dir_x, ball_dir_y;
int paddle_a_y, paddle_b_y;
int score_a, score_b;

void initialize_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dir_x = BALL_SPEED; // Move right
    ball_dir_y = BALL_SPEED; // Move down
    paddle_a_y = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center paddle A
    paddle_b_y = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center paddle B
    score_a = 0;
    score_b = 0;

    // Initialize field
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1) {
                field[i][j] = '|'; // Paddles
            } else {
                field[i][j] = ' ';
            }
        }
    }
}

void draw_field() {
    printf("\033[H\033[J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 1) {
                if (i >= paddle_a_y && i < paddle_a_y + PADDLE_HEIGHT) {
                    field[i][j] = '#'; // Paddle A
                } else {
                    field[i][j] = ' ';
                }
            } else if (j == WIDTH - 2) {
                if (i >= paddle_b_y && i < paddle_b_y + PADDLE_HEIGHT) {
                    field[i][j] = '#'; // Paddle B
                } else {
                    field[i][j] = ' ';
                }
            } else if (i == ball_y && j == ball_x) {
                field[i][j] = 'O'; // Ball
            } else {
                field[i][j] = ' ';
            }
            printf("%c", field[i][j]);
        }
        printf("\n");
    }
    printf("Score: Player A %d - %d Player B\n", score_a, score_b);
}

// Function to check for user input
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(r == 1) {
        return ch;
    }
    return 0;
}

void ai_move() {
    if (ball_y < paddle_b_y) {
        paddle_b_y--;
    } else if (ball_y >= paddle_b_y + PADDLE_HEIGHT) {
        paddle_b_y++;
    }
}

void update_game() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Ball collision with top and bottom
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dir_y = -ball_dir_y;
    }

    // Ball collision with paddles
    if (ball_x == 1) {
        if (ball_y >= paddle_a_y && ball_y < paddle_a_y + PADDLE_HEIGHT) {
            ball_dir_x = -ball_dir_x;
        } else {
            score_b++;
            initialize_game();
        }
    }

    if (ball_x == WIDTH - 2) {
        if (ball_y >= paddle_b_y && ball_y < paddle_b_y + PADDLE_HEIGHT) {
            ball_dir_x = -ball_dir_x;
        } else {
            score_a++;
            initialize_game();
        }
    }
}

int main() {
    char command;
    initialize_game();
    
    while (1) {
        draw_field();
        if (kbhit()) {
            command = kbhit();
            // Control Paddle A
            if (command == 'w' && paddle_a_y > 0) {
                paddle_a_y--;
            }
            if (command == 's' && paddle_a_y < HEIGHT - PADDLE_HEIGHT) {
                paddle_a_y++;
            }
            if (command == 'q') {
                break; // Quit the game
            }
        }

        ai_move();
        update_game();
        usleep(100000); // Control speed
    }

    return 0;
}