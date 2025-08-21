//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// Function to print remote control vehicle
void print_vehicle(int x, int y, char vehicle) {
    printf("%c", vehicle);
}

// Function to move remote control vehicle
void move_vehicle(int *x, int *y, int direction) {
    switch(direction) {
        case 0: // Up
            (*y)--;
            break;
        case 1: // Down
            (*y)++;
            break;
        case 2: // Left
            (*x)--;
            break;
        case 3: // Right
            (*x)++;
            break;
        default:
            break;
    }
}

// Function to generate random map
void generate_map(char map[HEIGHT][WIDTH]) {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
}

// Function to check if vehicle hit the wall
int check_collision(int x, int y) {
    if(x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generator

    char map[HEIGHT][WIDTH];
    generate_map(map);

    int vehicle_x = 0;
    int vehicle_y = 0;

    while(1) {
        system("clear"); // Clear console

        for(int i=0; i<HEIGHT; i++) {
            for(int j=0; j<WIDTH; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 0: // Up
                move_vehicle(&vehicle_x, &vehicle_y, 0);
                break;
            case 1: // Down
                move_vehicle(&vehicle_x, &vehicle_y, 1);
                break;
            case 2: // Left
                move_vehicle(&vehicle_x, &vehicle_y, 2);
                break;
            case 3: // Right
                move_vehicle(&vehicle_x, &vehicle_y, 3);
                break;
            default:
                printf("Invalid choice!\n");
        }

        if(check_collision(vehicle_x, vehicle_y)) {
            printf("You hit the wall!\n");
            break;
        }

        print_vehicle(vehicle_x, vehicle_y, '@');
    }

    return 0;
}