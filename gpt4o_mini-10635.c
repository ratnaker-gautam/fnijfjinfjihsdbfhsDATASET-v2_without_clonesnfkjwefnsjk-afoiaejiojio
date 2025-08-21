//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_PLAYERS 5
#define GRAVITY_CONSTANT 0.1

typedef struct {
    float x, y;
    float vx, vy;
    char symbol;
} Player;

typedef struct {
    float x, y;
    float mass;
    char symbol;
} CelestialBody;

Player players[MAX_PLAYERS];
CelestialBody bodies[3];
int playerCount = 0;
pthread_mutex_t playerMutex;
int running = 1;

void* updateGravity(void* arg) {
    while (running) {
        pthread_mutex_lock(&playerMutex);

        for (int i = 0; i < playerCount; i++) {
            for (int j = 0; j < 3; j++) {
                float dx = bodies[j].x - players[i].x;
                float dy = bodies[j].y - players[i].y;
                float distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    float force = GRAVITY_CONSTANT * bodies[j].mass / (distance * distance);
                    players[i].vx += force * (dx / distance);
                    players[i].vy += force * (dy / distance);
                }
            }

            players[i].x += players[i].vx;
            players[i].y += players[i].vy;

            // Boundary conditions
            if (players[i].x < 0) players[i].x = 0;
            if (players[i].x >= WIDTH) players[i].x = WIDTH - 1;
            if (players[i].y < 0) players[i].y = 0;
            if (players[i].y >= HEIGHT) players[i].y = HEIGHT - 1;
        }

        pthread_mutex_unlock(&playerMutex);
        usleep(100000); // Sleep for 100 milliseconds
    }
    return NULL;
}

void render() {
    char screen[HEIGHT][WIDTH] = { ' ' };

    for (int i = 0; i < playerCount; i++) {
        screen[(int)players[i].y][(int)players[i].x] = players[i].symbol;
    }

    for (int i = 0; i < 3; i++) {
        screen[(int)bodies[i].y][(int)bodies[i].x] = bodies[i].symbol;
    }

    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

void initBodies() {
    bodies[0] = (CelestialBody){5, 5, 10, 'O'};
    bodies[1] = (CelestialBody){15, 3, 20, 'X'};
    bodies[2] = (CelestialBody){8, 8, 15, '*'};

    for (int i = 0; i < 3; i++)
        bodies[i].x = rand() % WIDTH, bodies[i].y = rand() % HEIGHT;
}

void addPlayer(char symbol) {
    if (playerCount < MAX_PLAYERS) {
        players[playerCount++] = (Player){rand() % WIDTH, rand() % HEIGHT, 0, 0, symbol};
    }
}

void* playerControl(void* arg) {
    char symbol = *(char*)arg;
    while (running) {
        pthread_mutex_lock(&playerMutex);
        for (int i = 0; i < playerCount; i++) {
            if (players[i].symbol == symbol) {
                char input;
                printf("Control %c (W/A/S/D): ", symbol);
                scanf(" %c", &input);
                players[i].vx = 0;
                players[i].vy = 0;
                switch (input) {
                    case 'W': players[i].vy -= 1; break;
                    case 'S': players[i].vy += 1; break;
                    case 'A': players[i].vx -= 1; break;
                    case 'D': players[i].vx += 1; break;
                }
            }
        }
        pthread_mutex_unlock(&playerMutex);
    }
    return NULL;
}

int main() {
    pthread_t gravityThread[1];
    pthread_mutex_init(&playerMutex, NULL);

    srand(time(NULL));
    initBodies();
    char symbols[MAX_PLAYERS] = {'A', 'B', 'C', 'D', 'E'};
    
    for (int i = 0; i < 2; i++) { // Adding 2 players
        addPlayer(symbols[i]);
        pthread_create(&gravityThread[i % 1], NULL, playerControl, (void*)&symbols[i]);
    }

    pthread_create(&gravityThread[0], NULL, updateGravity, NULL);
    
    while (running) {
        render();
        usleep(300000); // Render every 300ms
    }

    running = 0; // Stop the threads
    for (int i = 0; i < 1; i++)
        pthread_join(gravityThread[i], NULL);

    pthread_mutex_destroy(&playerMutex);
    return 0;
}