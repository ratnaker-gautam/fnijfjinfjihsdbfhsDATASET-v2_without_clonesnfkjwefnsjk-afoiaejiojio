//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <math.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'
#define AI_PADDLE_OFFSET 1

int ball_x, ball_y, ball_velocity_x, ball_velocity_y;
int player_paddle_y, ai_paddle_y;

void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_velocity_x = (rand() % 2 == 0) ? 1 : -1;
    ball_velocity_y = (rand() % 2 == 0) ? 1 : -1;
    player_paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai_paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0) {
                // Left wall (Player Paddle)
                if (y >= player_paddle_y && y < player_paddle_y + PADDLE_HEIGHT) {
                    printf("%c", PADDLE_CHAR);
                } else {
                    printf(" ");
                }
            } else if (x == WIDTH - 1) {
                // Right wall (AI Paddle)
                if (y >= ai_paddle_y && y < ai_paddle_y + PADDLE_HEIGHT) {
                    printf("%c", PADDLE_CHAR);
                } else {
                    printf(" ");
                }
            } else if (x == ball_x && y == ball_y) {
                printf("%c", BALL_CHAR);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int result = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (result > 0) ? ch : 0;
}

void update() {
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_velocity_y = -ball_velocity_y; // Bounce off the top and bottom
    }

    ball_x += ball_velocity_x;
    ball_y += ball_velocity_y;

    if (ball_x == 0) {
        // Player missed the ball
        setup();
    } else if (ball_x == WIDTH - 1) {
        // AI missed the ball
        setup();
    }

    // Player paddle hit detection
    if (ball_x == 1 && ball_y >= player_paddle_y && ball_y < player_paddle_y + PADDLE_HEIGHT) {
        ball_velocity_x = -ball_velocity_x;
        ball_x = 1; // Reset ball position
    }

    // AI paddle logic
    if (ball_x == WIDTH - 2) {
        if (ball_y < ai_paddle_y) {
            ai_paddle_y--;
        } else if (ball_y >= ai_paddle_y + PADDLE_HEIGHT) {
            ai_paddle_y++;
        }
        ai_paddle_y = fmax(0, ai_paddle_y); // Keep AI within bounds
        ai_paddle_y = fmin(HEIGHT - PADDLE_HEIGHT, ai_paddle_y);
    }
}

int main() {
    srand(time(NULL));
    setup();
    
    while (1) {
        draw();
        update();
        
        int ch = kbhit();
        if (ch == 'q') break; // Quit the game
        else if (ch == 'w' && player_paddle_y > 0) player_paddle_y--;
        else if (ch == 's' && player_paddle_y < HEIGHT - PADDLE_HEIGHT) player_paddle_y++;
        
        usleep(100000); // Control game speed
    }
    
    return 0;
}