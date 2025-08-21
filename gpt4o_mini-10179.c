//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ROOM_SIZE 5
#define DUNGEON_SIZE 20

typedef struct {
    int x, y;
    int gold;
} Room;

Room dungeon[MAX_ROOMS];

void generate_dungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        dungeon[i].x = rand() % DUNGEON_SIZE;
        dungeon[i].y = rand() % DUNGEON_SIZE;
        dungeon[i].gold = (rand() % 100) + 1; // Gold between 1 and 100
    }
}

void print_dungeon() {
    char grid[DUNGEON_SIZE][DUNGEON_SIZE];
    memset(grid, '.', sizeof(grid)); // Fill the grid with empty spaces

    for (int i = 0; i < MAX_ROOMS; i++) {
        grid[dungeon[i].y][dungeon[i].x] = 'R'; // Mark room locations
    }

    printf("Dungeon Layout:\n");
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void explore_dungeon() {
    int totalGold = 0;
    int roomVisited[MAX_ROOMS] = {0};
    int currentRoom = 0;

    while (currentRoom < MAX_ROOMS) {
        char choice;
        printf("You have entered Room %d with %d gold! Do you want to (e)xplore another room or (q)uit?\n", 
                currentRoom + 1, dungeon[currentRoom].gold);
        totalGold += dungeon[currentRoom].gold;
        roomVisited[currentRoom] = 1;

        choice = getchar();
        getchar(); // To consume the newline character

        if (choice == 'e') {
            currentRoom++;
            if (currentRoom >= MAX_ROOMS) {
                printf("You have explored all rooms!\n");
                break;
            }
        } else if (choice == 'q') {
            break;
        } else {
            printf("Invalid choice! Please enter 'e' or 'q'.\n");
        }
    }
    printf("You collected a total of %d gold!\n", totalGold);
}

int main() {
    srand(time(NULL));
    generate_dungeon();
    print_dungeon();
    explore_dungeon();
    return 0;
}