//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define TREASURE_COUNT 5

char grid[SIZE][SIZE];
int treasures[TREASURE_COUNT][2];

void initialize_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = '-';
        }
    }
}

void place_treasures() {
    srand(time(NULL));
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] == 'T');

        grid[x][y] = 'T'; // Place treasure
        treasures[i][0] = x;
        treasures[i][1] = y;
    }
}

void print_grid() {
    printf("Current grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    initialize_grid();
    place_treasures();

    int found = 0;
    char choice;
    int x, y;

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("You need to find %d treasures hidden in a %dx%d grid.\n", TREASURE_COUNT, SIZE, SIZE);
    
    while (found < TREASURE_COUNT) {
        print_grid();
        printf("Enter your (x y) coordinates (0-%d) or 'q' to quit: ", SIZE - 1);
        if (scanf(" %c", &choice) && choice == 'q') {
            break;
        }
        ungetc(choice, stdin);
        if (scanf("%d %d", &x, &y) != 2 || x < 0 || y < 0 || x >= SIZE || y >= SIZE) {
            printf("Invalid input. Please enter valid coordinates.\n");
            continue;
        }

        if (grid[x][y] == 'T') {
            printf("Congratulations! You found a treasure at (%d, %d)!\n", x, y);
            found++;
            grid[x][y] = 'F'; // Mark found
        } else if (grid[x][y] == '-' || grid[x][y] == 'F') {
            printf("No treasure found at (%d, %d). Keep searching!\n", x, y);
        }
    }

    if (found == TREASURE_COUNT) {
        printf("Congratulations! You found all treasures!\n");
    } else {
        printf("You quit the game. Better luck next time!\n");
    }

    return 0;
}