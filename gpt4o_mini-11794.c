//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Vehicle;

void initialize_vehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
}

void print_grid(Vehicle *v) {
    system("clear"); // Use "cls" for Windows
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->y && j == v->x) {
                printf("R "); // R for Remote vehicle
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Use W/A/S/D to move the vehicle (Q to quit).\n");
}

int getch(void) {
    struct termios oldt, newt;
    int ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    return ch;
}

void move_vehicle(Vehicle *v, char command) {
    switch (command) {
        case 'w':
            if (v->y > 0) v->y--;
            break;
        case 's':
            if (v->y < GRID_SIZE - 1) v->y++;
            break;
        case 'a':
            if (v->x > 0) v->x--;
            break;
        case 'd':
            if (v->x < GRID_SIZE - 1) v->x++;
            break;
    }
}

int main() {
    Vehicle vehicle;

    initialize_vehicle(&vehicle);
    char command;

    while (1) {
        print_grid(&vehicle);
        command = getch();

        if (command == 'q') {
            break; // Quit the program
        }

        move_vehicle(&vehicle, command);
    }

    printf("Exiting simulation. Goodbye!\n");
    return 0;
}