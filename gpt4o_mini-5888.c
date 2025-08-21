//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_OBSTACLES 5
#define MAP_SIZE 10

typedef enum { EMPTY, OBSTACLE, START, GOAL } CellType;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    bool alive;
} Knight;

typedef struct {
    Position position;
    CellType map[MAP_SIZE][MAP_SIZE];
} DragonCarriage;

void initializeMap(DragonCarriage *carriage) {
    for(int i = 0; i < MAP_SIZE; i++)
        for(int j = 0; j < MAP_SIZE; j++)
            carriage->map[i][j] = EMPTY;

    carriage->map[0][0] = START;    // Starting position of the carriage
    carriage->map[MAP_SIZE - 1][MAP_SIZE - 1] = GOAL; // Goal position

    for (int i = 0; i < MAX_OBSTACLES; i++) {
        int x = rand() % MAP_SIZE;
        int y = rand() % MAP_SIZE;
        if (carriage->map[x][y] == EMPTY) {
            carriage->map[x][y] = OBSTACLE;
        } else {
            i--; // Try again to place the obstacle
        }
    }
}

void printMap(DragonCarriage *carriage) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            switch (carriage->map[i][j]) {
                case EMPTY:     printf(". "); break;
                case OBSTACLE:  printf("X "); break;
                case START:     printf("S "); break;
                case GOAL:      printf("G "); break;
            }
        }
        printf("\n");
    }
}

bool moveCarriage(DragonCarriage *carriage, Knight *knight, char direction) {
    int new_x = carriage->position.x;
    int new_y = carriage->position.y;

    if(direction == 'w') new_x--;
    else if(direction == 's') new_x++;
    else if(direction == 'a') new_y--;
    else if(direction == 'd') new_y++;

    if(new_x < 0 || new_x >= MAP_SIZE || new_y < 0 || new_y >= MAP_SIZE)
        return false; // Out of bounds

    if(carriage->map[new_x][new_y] == OBSTACLE)
        return false; // Collision with an obstacle

    carriage->map[carriage->position.x][carriage->position.y] = EMPTY; // Clear the old position
    carriage->position.x = new_x;
    carriage->position.y = new_y;
    carriage->map[new_x][new_y] = START; // Move to new position

    if(new_x == MAP_SIZE - 1 && new_y == MAP_SIZE - 1) {
        knight->alive = false; // Goal reached
    }

    return true;
}

int main() {
    srand(time(NULL));
    DragonCarriage carriage = { .position = {0, 0} };
    Knight knight = { .pos = {0, 0}, .alive = true };

    initializeMap(&carriage);
    carriage.map[0][0] = START; // Positioning the carriage
    printMap(&carriage);

    char command;
    while (knight.alive) {
        printf("Command the Dragon Carriage (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);

        if (command == 'q') {
            printf("Farewell, brave knight!\n");
            break;
        }

        if (moveCarriage(&carriage, &knight, command)) {
            printMap(&carriage);
        } else {
            printf("Alas! You cannot move that way!\n");
        }
    }

    if (!knight.alive) {
        printf("Huzzah! You have reached the goal!\n");
    }

    return 0;
}