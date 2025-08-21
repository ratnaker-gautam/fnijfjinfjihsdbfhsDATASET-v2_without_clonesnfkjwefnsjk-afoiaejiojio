//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_HEARTS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int heartsCollected;
} Hero;

char forest[HEIGHT][WIDTH];
Hero hero;

void initialize_forest() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Fill with empty space
            forest[i][j] = '.';
        }
    }
}

void place_hero() {
    hero.pos.x = rand() % WIDTH;
    hero.pos.y = rand() % HEIGHT;
    forest[hero.pos.y][hero.pos.x] = 'H'; // 'H' marks the hero
}

void place_hearts() {
    for (int i = 0; i < MAX_HEARTS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        
        // Ensure we don't place hearts where the hero is
        while (forest[y][x] != '.') {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }
        forest[y][x] = '♥'; // '♥' marks a heart
    }
}

void print_forest() {
    printf("Mystical Forest of Love:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", forest[i][j]);
        }
        printf("\n");
    }
    printf("Hearts Collected: %d\n", hero.heartsCollected);
}

void move_hero(char direction) {
    int newX = hero.pos.x;
    int newY = hero.pos.y;
    
    switch (direction) {
        case 'w': newY--; break; // Up
        case 's': newY++; break; // Down
        case 'a': newX--; break; // Left
        case 'd': newX++; break; // Right
    }

    // Check for boundaries
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        // Check for heart
        if (forest[newY][newX] == '♥') {
            hero.heartsCollected++;
        }
        
        // Move the hero in the forest
        forest[hero.pos.y][hero.pos.x] = '.'; // Clear old position
        hero.pos.x = newX;
        hero.pos.y = newY;
        forest[hero.pos.y][hero.pos.x] = 'H'; // Set new position
    }
}

int main() {
    srand(time(NULL));
    initialize_forest();
    place_hero();
    place_hearts();
    
    char choice;
    while (1) {
        print_forest();
        printf("Move (w-a-s-d) or quit (q): ");
        scanf(" %c", &choice);
        
        if (choice == 'q') {
            printf("Thank you for exploring the forest of love! You collected %d hearts.\n", hero.heartsCollected);
            break;
        }
        
        move_hero(choice);
    }

    return 0;
}