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

void init_vehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
}

void draw_grid(Vehicle *v) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->y && j == v->x)
                printf("V ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

int getch() {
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

void move_vehicle(Vehicle *v, char direction) {
    switch (direction) {
        case 'w': if (v->y > 0) v->y--; break; // Move up
        case 's': if (v->y < GRID_SIZE - 1) v->y++; break; // Move down
        case 'a': if (v->x > 0) v->x--; break; // Move left
        case 'd': if (v->x < GRID_SIZE - 1) v->x++; break; // Move right
    }
}

int main() {
    Vehicle v;
    init_vehicle(&v);
    char command;

    printf("Remote Control Vehicle Simulation!\n");
    printf("Controls: 'w' (up), 's' (down), 'a' (left), 'd' (right), 'q' (quit)\n");

    while (1) {
        draw_grid(&v);
        command = getch();
        if (command == 'q') break;
        move_vehicle(&v, command);
        system("clear"); // Clear the terminal for better visual
    }

    printf("Simulation ended. Goodbye!\n");
    return 0;
}