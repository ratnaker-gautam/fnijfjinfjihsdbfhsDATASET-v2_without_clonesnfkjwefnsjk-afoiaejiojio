//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct {
    int x, y;
    int directionX, directionY;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

Ball ball;
Paddle player, opponent;
int running = 1;

void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.directionX = 1;
    ball.directionY = 1;

    player.x = 1;
    player.y = HEIGHT / 2 - 2;
    player.score = 0;

    opponent.x = WIDTH - 2;
    opponent.y = HEIGHT / 2 - 2;
    opponent.score = 0;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1) {
                printf("#");
            } else if (j == ball.x && i == ball.y) {
                printf("O");
            } else if (j == player.x && i >= player.y && i < player.y + 3) {
                printf("P");
            } else if (j == opponent.x && i >= opponent.y && i < opponent.y + 3) {
                printf("A");
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    printf("Player Score: %d  Opponent Score: %d\n", player.score, opponent.score);
}

void update_ball() {
    ball.x += ball.directionX;
    ball.y += ball.directionY;

    // Bounce off the top and bottom walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.directionY *= -1;
    }

    // Bounce off paddles
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y <= player.y + 2) {
        ball.directionX *= -1;
    }
    if (ball.x == opponent.x - 1 && ball.y >= opponent.y && ball.y <= opponent.y + 2) {
        ball.directionX *= -1;
    }

    // Reset ball if out of bounds
    if (ball.x <= 0) {
        opponent.score++;
        init_game();
    } else if (ball.x >= WIDTH - 1) {
        player.score++;
        init_game();
    }
}

void* opponent_ai(void* arg) {
    while (running) {
        if (ball.directionX > 0) { // Only move AI if ball is heading towards it
            if (ball.y < opponent.y) {
                opponent.y--;
            } else if (ball.y > opponent.y + 2) {
                opponent.y++;
            }
        }
        if (opponent.y < 0) opponent.y = 0;
        if (opponent.y > HEIGHT - 3) opponent.y = HEIGHT - 3;
        usleep(100000); // Wait for a short while
    }
    return NULL;
}

void setup_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~ICANON;
    new_settings.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

void reset_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag |= ICANON;
    new_settings.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void* player_control(void* arg) {
    while(running) {
        if (kbhit()) {
            char c = getchar();
            if (c == 'w' && player.y > 0) player.y--;
            if (c == 's' && player.y < HEIGHT - 3) player.y++;
            if (c == 'q') running = 0; // Quit the game
        }
        usleep(10000); // Reduce CPU usage
    }
    return NULL;
}

int main() {
    setup_terminal();
    init_game();

    pthread_t ai_thread, player_thread;
    pthread_create(&ai_thread, NULL, opponent_ai, NULL);
    pthread_create(&player_thread, NULL, player_control, NULL);

    while (running) {
        draw();
        update_ball();
        usleep(100000); // Speed of the game
    }

    reset_terminal();
    pthread_cancel(ai_thread);
    pthread_cancel(player_thread);
    printf("Game Over! Final Score - Player: %d, Opponent: %d\n", player.score, opponent.score);
    return 0;
}