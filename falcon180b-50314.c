//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3

// Define vehicle struct
typedef struct {
    char symbol;
    int x, y;
    int dx, dy;
} Vehicle;

// Function prototypes
void init_screen(void);
void draw_vehicle(Vehicle *vehicle);
void move_vehicle(Vehicle *vehicle);
void handle_input(Vehicle *vehicle);

int main() {
    srand(time(NULL));

    Vehicle vehicle = { 'X', rand() % WIDTH, rand() % HEIGHT, SPEED, 0 };

    init_screen();

    while (1) {
        move_vehicle(&vehicle);
        draw_vehicle(&vehicle);
        handle_input(&vehicle);
    }

    return 0;
}

// Initialize screen
void init_screen(void) {
    system("clear");
    printf("Remote Control Vehicle Simulation\n");
}

// Draw vehicle on screen
void draw_vehicle(Vehicle *vehicle) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == vehicle->x && j == vehicle->y) {
                printf("%c", vehicle->symbol);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Move vehicle on screen
void move_vehicle(Vehicle *vehicle) {
    if (vehicle->x < 0 || vehicle->x >= WIDTH - 1 || vehicle->y < 0 || vehicle->y >= HEIGHT - 1) {
        vehicle->dx = -vehicle->dx;
        vehicle->dy = -vehicle->dy;
    }

    vehicle->x += vehicle->dx;
    vehicle->y += vehicle->dy;
}

// Handle user input
void handle_input(Vehicle *vehicle) {
    char input;

    printf("Enter command (w/a/s/d): ");
    scanf("%c", &input);

    switch (input) {
        case 'w':
            vehicle->dy = -SPEED;
            break;
        case 'a':
            vehicle->dx = -SPEED;
            break;
        case's':
            vehicle->dy = SPEED;
            break;
        case 'd':
            vehicle->dx = SPEED;
            break;
        default:
            printf("Invalid command\n");
    }
}