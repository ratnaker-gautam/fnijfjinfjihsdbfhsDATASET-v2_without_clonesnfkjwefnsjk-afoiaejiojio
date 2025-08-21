//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // for usleep
#include <termios.h> // for terminal input
#include <fcntl.h>   // for non-blocking input

#define WIDTH 20
#define HEIGHT 10
#define BALL_COUNT 5
#define GRAVITY 1.0
#define BOUNCE_DAMPING 0.8

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Ball;

Ball balls[BALL_COUNT];

void init_balls() {
    for (int i = 0; i < BALL_COUNT; i++) {
        balls[i].x = rand() % WIDTH;
        balls[i].y = rand() % HEIGHT;
        balls[i].vx = (rand() % 200 - 100) / 50.0; // Random horizontal speed
        balls[i].vy = (rand() % 200 - 100) / 50.0; // Random vertical speed
    }
}

void update_balls() {
    for (int i = 0; i < BALL_COUNT; i++) {
        balls[i].vy += GRAVITY * 0.1; // Apply gravity
        balls[i].x += balls[i].vx;
        balls[i].y += balls[i].vy;

        // Bounce off the walls
        if (balls[i].x <= 0 || balls[i].x >= WIDTH) {
            balls[i].vx = -balls[i].vx * BOUNCE_DAMPING;
            balls[i].x = balls[i].x <= 0 ? 0 : WIDTH;
        }
        // Bounce off the ground
        if (balls[i].y >= HEIGHT) {
            balls[i].vy = -balls[i].vy * BOUNCE_DAMPING;
            balls[i].y = HEIGHT;
        }

        // Reset position if balls fall below the screen
        if (balls[i].y < 0) {
            balls[i].y = 0;
            balls[i].vy = 0;
        }
    }
}

void draw() {
    system("clear"); // Clear the console

    char canvas[HEIGHT][WIDTH + 1];

    // Initialize the canvas
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
        canvas[y][WIDTH] = '\0'; // Null-terminate string
    }

    // Draw balls on the canvas
    for (int i = 0; i < BALL_COUNT; i++) {
        if ((int)balls[i].y < HEIGHT && (int)balls[i].x < WIDTH) {
            canvas[(int)balls[i].y][(int)balls[i].x] = 'O';
        }
    }

    // Print the canvas
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", canvas[y]);
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    init_balls();

    while (1) {
        draw();
        update_balls();
        usleep(100000); // Sleep for 100 ms

        if (kbhit()) {
            char c = getchar();
            if (c == 'q') { // Press 'q' to quit the simulation
                break;
            }
        }
    }

    return 0;
}