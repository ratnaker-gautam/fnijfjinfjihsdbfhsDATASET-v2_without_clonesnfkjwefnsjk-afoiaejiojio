//GPT-4o-mini DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10
#define MAX_ITEMS 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[20];
    Position position;
} Item;

char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#','#','#','#','#','#','#','#','#','#'},
    {'#',' ',' ','#',' ','#',' ',' ',' ','#'},
    {'#',' ','#','#',' ','#','#','#',' ','#'},
    {'#',' ',' ',' ',' ',' ','#',' ',' ','#'},
    {'#','#','#','#','#',' ','#','#','#','#'},
    {'#',' ',' ',' ','#',' ',' ',' ',' ' ,'#'},
    {'#',' ','#','#',' ','#','#','#',' ' ,'#'},
    {'#',' ',' ',' ','#',' ',' ','#',' ' ,'#'},
    {'#','#','#','#','#',' ','#','#','#','#'},
    {'#','#','#','#','#','#','#','#','#','#'}
};

Item items[MAX_ITEMS];
int collectedItems = 0;

void initializeItems() {
    strcpy(items[0].name, "Key");
    items[0].position.x = 2;
    items[0].position.y = 1;

    strcpy(items[1].name, "Treasure");
    items[1].position.x = 7;
    items[1].position.y = 6;

    strcpy(items[2].name, "Map");
    items[2].position.x = 4;
    items[2].position.y = 8;
}

void printMaze(Position playerPosition) {
    system("clear");
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (x == playerPosition.x && y == playerPosition.y) {
                printf("P ");
            } else if (maze[y][x] == '#') {
                printf("# ");
            } else {
                int itemFound = 0;
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (items[i].position.x == x && items[i].position.y == y) {
                        printf("I ");
                        itemFound = 1;
                        break;
                    }
                }
                if (!itemFound) {
                    printf("  ");
                }
            }
        }
        printf("\n");
    }
    printf("Items collected: %d/%d\n", collectedItems, MAX_ITEMS);
}

int main() {
    Position playerPosition = {1, 1};
    char command[10];

    initializeItems();

    srand(time(NULL));

    while (1) {
        printMaze(playerPosition);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "q") == 0) {
            printf("Thanks for playing!\n");
            break;
        }

        Position newPosition = playerPosition;

        if (strcmp(command, "w") == 0) {
            newPosition.y--;
        } else if (strcmp(command, "a") == 0) {
            newPosition.x--;
        } else if (strcmp(command, "s") == 0) {
            newPosition.y++;
        } else if (strcmp(command, "d") == 0) {
            newPosition.x++;
        } else {
            printf("Invalid command!\n");
            continue;
        }

        // Check if new position is within bounds and not a wall
        if (newPosition.x >= 0 && newPosition.x < MAZE_WIDTH &&
            newPosition.y >= 0 && newPosition.y < MAZE_HEIGHT &&
            maze[newPosition.y][newPosition.x] != '#') {
            playerPosition = newPosition;

            // Check for item collection
            for (int i = 0; i < MAX_ITEMS; i++) {
                if (items[i].position.x == playerPosition.x && items[i].position.y == playerPosition.y) {
                    printf("You collected a %s!\n", items[i].name);
                    collectedItems++;
                    items[i].position.x = -1; // Mark item as collected
                    items[i].position.y = -1;
                    break;
                }
            }
        } else {
            printf("You can't go that way!\n");
        }

        if (collectedItems == MAX_ITEMS) {
            printf("Congratulations! You've collected all items!\n");
            break;
        }
    }

    return 0;
}