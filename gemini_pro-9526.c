//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define KEY_UP 'w'
#define KEY_DOWN 's'
#define KEY_LEFT 'a'
#define KEY_RIGHT 'd'
#define KEY_QUIT 'q'

struct vehicle {
    int x;
    int y;
    int dir;
};

struct vehicle car1;
struct vehicle car2;

void move_car(struct vehicle *car, char key) {
    switch (key) {
        case KEY_UP:
            if (car->dir == 0) car->y--;
            break;
        case KEY_DOWN:
            if (car->dir == 0) car->y++;
            break;
        case KEY_LEFT:
            if (car->dir == 1) car->x--;
            break;
        case KEY_RIGHT:
            if (car->dir == 1) car->x++;
            break;
    }
}

void draw_car(struct vehicle *car) {
    printf("\033[%d;%dH", car->y, car->x);
    if (car->dir == 0) printf("^");
    else if (car->dir == 1) printf(">");
}

void clear_screen() {
    printf("\033[2J");
}

int main() {
    // Initialize terminal
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Initialize cars
    car1.x = 10;
    car1.y = 10;
    car1.dir = 0;

    car2.x = 20;
    car2.y = 20;
    car2.dir = 1;

    while (1) {
        // Clear screen
        clear_screen();

        // Draw cars
        draw_car(&car1);
        draw_car(&car2);

        // Read key
        char key = getchar();

        // Handle key
        if (key == KEY_QUIT) break;
        move_car(&car1, key);
        move_car(&car2, key);
    }

    // Restore terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return 0;
}