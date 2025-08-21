//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SYMBOL 'O'
#define PLAYER_SYMBOL '|'
#define AI_SYMBOL '|'
#define EMPTY ' '

char screen[HEIGHT][WIDTH];
int ball_x, ball_y, ball_dir_x, ball_dir_y;
int player_y, ai_y;
int score_player, score_ai;

void init_game() {
    // Initialize positions
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dir_x = 1; // 1: moving right, -1: moving left
    ball_dir_y = 1; // 1: moving down, -1: moving up
    player_y = HEIGHT / 2 - PADDLE_SIZE / 2;
    ai_y = HEIGHT / 2 - PADDLE_SIZE / 2;
    score_player = score_ai = 0;

    // Initialize screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = EMPTY;
        }
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    printf("Player Score: %d   AI Score: %d\n", score_player, score_ai);
}

void update_ball() {
    // Move the ball
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Check for collisions
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dir_y *= -1; // Bounce off top and bottom walls
    }

    if (ball_x <= 1) { // Player's side
        if (ball_y >= player_y && ball_y < player_y + PADDLE_SIZE) {
            ball_dir_x *= -1; // Bounce back
        } else {
            score_ai++;
            init_game(); // Reset on miss
        }
    }

    if (ball_x >= WIDTH - 2) { // AI's side
        if (ball_y >= ai_y && ball_y < ai_y + PADDLE_SIZE) {
            ball_dir_x *= -1; // Bounce back
        } else {
            score_player++;
            init_game(); // Reset on miss
        }
    }
}

void update_ai() {
    if (ball_y < ai_y) {
        ai_y = ai_y > 0 ? ai_y - 1 : 0; // Move up
    } 
    if (ball_y > ai_y + PADDLE_SIZE - 1) {
        ai_y = ai_y < HEIGHT - PADDLE_SIZE ? ai_y + 1 : HEIGHT - PADDLE_SIZE; // Move down
    }
}

void update_player(int direction) {
    player_y += direction;
    if (player_y < 0) player_y = 0;
    if (player_y > HEIGHT - PADDLE_SIZE) player_y = HEIGHT - PADDLE_SIZE;
}

void refresh_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = EMPTY; // Clear screen
        }
    }

    // Draw paddles
    for (int i = 0; i < PADDLE_SIZE; i++) {
        screen[player_y + i][0] = PLAYER_SYMBOL; // Player paddle
        screen[ai_y + i][WIDTH - 1] = AI_SYMBOL; // AI paddle
    }

    // Draw ball
    screen[ball_y][ball_x] = BALL_SYMBOL;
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

    if (result == 1) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int read_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w') return -1; // Move up
        else if (ch == 's') return 1; // Move down
    }
    return 0;
}

int main() {
    init_game();

    while (1) {
        refresh_screen();
        draw();
        update_ball();
        update_ai();
        int player_move = read_input();
        update_player(player_move);
        usleep(100000); // Control the speed of the game
    }

    return 0;
}