//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10
#define MAX_PLAYERS 2

char board[HEIGHT][WIDTH];
int player_paddles[MAX_PLAYERS];
int scores[MAX_PLAYERS];

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            board[i + 1][j * 4 + 2] = '#';
            board[i + 1][j * 4 + 3] = '#';
            board[i + 1][j * 4 + 4] = '#';
        }
    }
}

void display_board(int current_player) {
    system("clear");
    printf("Player 1 Score: %d\tPlayer 2 Score: %d\n\n", scores[0], scores[1]);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == player_paddles[current_player]) {
                putchar('-');
            } else if (j == player_paddles[current_player] + 1) {
                putchar('-');
            } else if (j == player_paddles[current_player] - 1) {
                putchar('-');
            } else {
                putchar(board[i][j]);
            }
        }
        putchar('\n');
    }
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_paddle(int current_player, int move) {
    if (move == 1 && player_paddles[current_player] > 0) {
        player_paddles[current_player]--;
    } else if (move == 2 && player_paddles[current_player] < WIDTH - 3) {
        player_paddles[current_player]++;
    }
}

void move_ball(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dx *= -1; // Bounce off the walls
    }
    
    if (ball->y <= 0) {
        ball->dy *= -1; // Bounce off the top
    }

    if (ball->y >= HEIGHT - 1) {
        ball->dy *= -1; // Game Over
        printf("Ball fell!\n");
        exit(0);
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT - 2, 1, -1};
    int current_player = 0;

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_paddles[i] = WIDTH / 2;
        scores[i] = 0;
    }

    initialize_board();

    while (1) {
        display_board(current_player);
        move_ball(&ball);
        
        // Paddle collision
        if (ball.y == HEIGHT - 1 && (ball.x >= player_paddles[current_player] - 1 && ball.x <= player_paddles[current_player] + 1)) {
            ball.dy *= -1;
            scores[current_player]++;
        }

        // Brick collision
        if (ball.y >= 1 && ball.y < BRICK_ROWS + 1 && board[ball.y][ball.x] == '#') {
            board[ball.y][ball.x] = ' ';
            ball.dy *= -1;
            scores[current_player]++;
        }

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') update_paddle(current_player, 1);
            else if (ch == 'd') update_paddle(current_player, 2);
            else if (ch == 'q') break; // Quit
            
            current_player = (current_player + 1) % MAX_PLAYERS; // Switch player
        }

        usleep(100000); // Control the speed of the game loop
    }

    return 0;
}