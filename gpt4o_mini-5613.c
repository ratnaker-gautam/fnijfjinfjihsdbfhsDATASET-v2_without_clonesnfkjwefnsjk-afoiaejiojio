//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define GRAVITY 0.1
#define MAX_PARTICLES 10

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

void initialize_particle(Particle *p);
void update_particle(Particle *p);
void render(Particle particles[], int count);
int kbhit();
char getch();

int main() {
    Particle particles[MAX_PARTICLES];
    int particle_count = 0;
    char command;

    // Initialize particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        initialize_particle(&particles[i]);
        particle_count++;
    }

    while(1) {
        // Update particles
        for (int i = 0; i < particle_count; i++) {
            update_particle(&particles[i]);
        }

        // Render
        render(particles, particle_count);

        // Handle user input
        if (kbhit()) {
            command = getch();
            if (command == '+') {
                for (int i = 0; i < particle_count; i++) {
                    particles[i].vx += 0.1;
                    particles[i].vy += 0.1;
                }
            } else if (command == '-') {
                for (int i = 0; i < particle_count; i++) {
                    particles[i].vx -= 0.1;
                    particles[i].vy -= 0.1;
                }
            } else if (command == 'q') {
                break; // quit
            }
        }

        usleep(100000); // Sleep for 100 ms
    }

    return 0;
}

void initialize_particle(Particle *p) {
    p->x = rand() % WIDTH;
    p->y = rand() % HEIGHT;
    p->vx = ((rand() % 200) - 100) / 100.0; // Random velocity between -1.0 and 1.0
    p->vy = ((rand() % 200) - 100) / 100.0; // Random velocity between -1.0 and 1.0
}

void update_particle(Particle *p) {
    // Apply gravity
    p->vy += GRAVITY;

    // Update position
    p->x += p->vx;
    p->y += p->vy;

    // Bounce off walls
    if (p->x < 0 || p->x >= WIDTH) {
        p->vx = -p->vx;
    }
    if (p->y < 0 || p->y >= HEIGHT) {
        p->vy = -p->vy;
    }

    // Keep within bounds
    if (p->x < 0) p->x = 0;
    if (p->x >= WIDTH) p->x = WIDTH - 1;
    if (p->y < 0) p->y = 0;
    if (p->y >= HEIGHT) p->y = HEIGHT - 1;
}

void render(Particle particles[], int count) {
    // Clear screen (ANSI escape code)
    printf("\033[H\033[J");

    // Create a 2D grid
    char grid[HEIGHT][WIDTH + 1];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
        grid[i][WIDTH] = '\0';
    }

    // Place particles on the grid
    for (int i = 0; i < count; i++) {
        int x = (int)(particles[i].x);
        int y = (int)(particles[i].y);
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            grid[y][x] = 'o';
        }
    }

    // Print the grid
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", grid[i]);
    }

    printf("Press + to increase speed, - to decrease speed, q to quit.\n");
}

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
        return 1; // There is a character to read
    }
    return 0; // No character to read
}

char getch() {
    return getchar();
}