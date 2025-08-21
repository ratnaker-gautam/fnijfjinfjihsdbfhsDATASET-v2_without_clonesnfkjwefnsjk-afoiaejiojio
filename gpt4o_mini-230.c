//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

Ball ball;
Paddle player, ai;

void setup() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;

    player.x = 1;
    player.y = HEIGHT / 2;
    player.score = 0;

    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2;
    ai.score = 0;
}

void draw() {
    system("clear"); // Clear the terminal screen

    // Draw top border
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    // Draw game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0)      // Player paddle
                printf("|");
            else if (j == WIDTH - 1) // AI paddle
                printf("|");
            else if (j == ball.x && i == ball.y)
                printf("O"); // Ball
            else if (j == player.x && i >= player.y - 1 && i <= player.y + 1)
                printf("#"); // Player paddle
            else if (j == ai.x && i >= ai.y - 1 && i <= ai.y + 1)
                printf("#"); // AI paddle
            else 
                printf(" ");
        }
        printf("\n");
    }

    // Draw bottom border
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");
    printf("Player Score: %d  AI Score: %d\n", player.score, ai.score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (res == 1) {
        return ch;
    }
    return 0;
}

void update() {
    ball.x += 1; // Move ball to the right
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.y = (ball.y <= 0) ? 1 : HEIGHT - 2; // Bounce ball vertically
    }

    if (ball.x == player.x + 1 && ball.y >= player.y - 1 && ball.y <= player.y + 1) {
        ball.x = player.x + 1;
    } else if (ball.x == ai.x - 1 && ball.y >= ai.y - 1 && ball.y <= ai.y + 1) {
        ball.x = ai.x - 1;
    } else if (ball.x >= WIDTH) {
        player.score++;
        setup(); // Reset on score
    } else if (ball.x < 0) {
        ai.score++;
        setup(); // Reset on score
    }

    // Simple AI for movement
    if (ai.y < ball.y) ai.y++;
    else if (ai.y > ball.y) ai.y--;
    // Limit AI paddle position
    if (ai.y < 1) ai.y = 1;
    if (ai.y > HEIGHT - 2) ai.y = HEIGHT - 2;
}

int main() {
    setup();
    while (true) {
        draw();
        update();
        int key = kbhit();
        if (key == 'w' && player.y > 1) player.y--; // Move up
        else if (key == 's' && player.y < HEIGHT - 2) player.y++; // Move down
        usleep(100000); // Control game speed
    }
    return 0;
}