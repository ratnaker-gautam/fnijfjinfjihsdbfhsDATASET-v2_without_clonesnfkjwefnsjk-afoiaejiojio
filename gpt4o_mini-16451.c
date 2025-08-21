//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_CARS 5

typedef struct {
    int x, y;
    char symbol;
    bool active;
} Car;

Car cars[NUM_CARS];
char grid[HEIGHT][WIDTH];

pthread_mutex_t grid_mutex;
bool running = true;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '.';
        }
    }
}

void place_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % WIDTH;
        cars[i].y = rand() % HEIGHT;
        cars[i].symbol = 'A' + i;
        cars[i].active = true;
        grid[cars[i].y][cars[i].x] = cars[i].symbol;
    }
}

void print_grid() {
    pthread_mutex_lock(&grid_mutex);
    system("clear"); // Clear the terminal for better display
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    pthread_mutex_unlock(&grid_mutex);
}

void move_car(Car *car) {
    if (!car->active) return;

    grid[car->y][car->x] = '.'; // Remove car from current position

    // Random movement: up, down, left, right
    int direction = rand() % 4;
    switch (direction) {
        case 0: // up
            if (car->y > 0) car->y--;
            break;
        case 1: // down
            if (car->y < HEIGHT - 1) car->y++;
            break;
        case 2: // left
            if (car->x > 0) car->x--;
            break;
        case 3: // right
            if (car->x < WIDTH - 1) car->x++;
            break;
    }

    // If it's an occupied cell, stop the car
    if (grid[car->y][car->x] != '.') {
        car->active = false;
    } else {
        grid[car->y][car->x] = car->symbol; // Place car in new position
    }
}

void *traffic_simulation(void *arg) {
    while (running) {
        for (int i = 0; i < NUM_CARS; i++) {
            move_car(&cars[i]);
        }
        print_grid();
        usleep(500000); // Delay for half a second
    }
    return NULL;
}

void start_simulation() {
    srand(time(NULL));
    initialize_grid();
    place_cars();
    
    pthread_t tid;
    pthread_create(&tid, NULL, traffic_simulation, NULL);
    
    // Keep the simulation running until user input
    getchar();
    running = false;
    pthread_join(tid, NULL);
}

int main() {
    pthread_mutex_init(&grid_mutex, NULL);
    printf("Press Enter to start the traffic simulation...\n");
    getchar();
    
    start_simulation();
    
    pthread_mutex_destroy(&grid_mutex);
    printf("Traffic simulation ended.\n");
    return 0;
}