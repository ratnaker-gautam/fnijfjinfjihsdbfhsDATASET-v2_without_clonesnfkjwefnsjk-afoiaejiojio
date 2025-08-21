//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    char name[50];
    int value;
} Item;

typedef struct {
    char name[50];
    int health;
    int attack;
} Monster;

void generate_dungeon() {
    // Generate a random dungeon layout
    int rows = rand() % 20 + 1;
    int columns = rand() % 20 + 1;
    int width = rows * 50;
    int height = columns * 50;
    int grid[rows][columns];
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            grid[i][j] = rand() % 3;
        }
    }
    
    // Print the dungeon layout
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void generate_items() {
    // Generate a random number of items
    int num_items = rand() % 20 + 1;
    
    // Generate the items and their values
    Item items[num_items];
    for (int i = 0; i < num_items; i++) {
        srand(time(NULL));
        int value = rand() % 1000 + 1;
        strcpy(items[i].name, "Item ");
        sprintf(items[i].name + 5, "%d", value);
    }
    
    // Print the items and their values
    for (int i = 0; i < num_items; i++) {
        printf("%s (%d)\n", items[i].name, items[i].value);
    }
}

void generate_monsters() {
    // Generate a random number of monsters
    int num_monsters = rand() % 20 + 1;
    
    // Generate the monsters and their health and attack values
    Monster monsters[num_monsters];
    for (int i = 0; i < num_monsters; i++) {
        srand(time(NULL));
        int health = rand() % 100 + 1;
        int attack = rand() % 10 + 1;
        strcpy(monsters[i].name, "Monster ");
        sprintf(monsters[i].name + 7, "%d", health);
        sprintf(monsters[i].name + 12, "%d", attack);
    }
    
    // Print the monsters and their health and attack values
    for (int i = 0; i < num_monsters; i++) {
        printf("%s (%d health, %d attack)\n", monsters[i].name, monsters[i].health, monsters[i].attack);
    }
}

int main() {
    generate_dungeon();
    generate_items();
    generate_monsters();
    
    return 0;
}