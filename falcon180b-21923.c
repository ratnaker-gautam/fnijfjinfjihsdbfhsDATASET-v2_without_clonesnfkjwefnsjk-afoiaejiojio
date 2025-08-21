//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define PIPE_COLOR '|'
#define WATER_COLOR '~'
#define DIRT_COLOR '.'

void init_world(char world[HEIGHT][WIDTH]);
void print_world(const char world[HEIGHT][WIDTH]);
void percolate(char world[HEIGHT][WIDTH]);
void add_water(int x, int y, char world[HEIGHT][WIDTH]);
int count_neighbours(int x, int y, const char world[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));

    char world[HEIGHT][WIDTH];
    init_world(world);

    while (1) {
        system("clear");
        print_world(world);
        percolate(world);

        int choice;
        printf("\nPress 1 to add water, 0 to exit: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        int x, y;
        printf("Enter coordinates (x y): ");
        scanf("%d %d", &x, &y);

        add_water(x, y, world);
    }

    return 0;
}

void init_world(char world[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            world[i][j] = DIRT_COLOR;
        }
    }
}

void print_world(const char world[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", world[i][j]);
        }
        printf("\n");
    }
}

void percolate(char world[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (world[i][j] == WATER_COLOR) {
                int neighbours = count_neighbours(i, j, world);

                if (neighbours == 3) {
                    world[i][j] = PIPE_COLOR;
                } else if (neighbours > 3) {
                    world[i][j] = DIRT_COLOR;
                }
            }
        }
    }
}

void add_water(int x, int y, char world[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && world[y][x] == DIRT_COLOR) {
        world[y][x] = WATER_COLOR;
    }
}

int count_neighbours(int x, int y, const char world[HEIGHT][WIDTH]) {
    int count = 0;

    if (x > 0 && world[y][x - 1] == WATER_COLOR) {
        ++count;
    }

    if (x < WIDTH - 1 && world[y][x + 1] == WATER_COLOR) {
        ++count;
    }

    if (y > 0 && world[y - 1][x] == WATER_COLOR) {
        ++count;
    }

    if (y < HEIGHT - 1 && world[y + 1][x] == WATER_COLOR) {
        ++count;
    }

    return count;
}