//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS]; // Haunted house map
int playerRow, playerCol; // Player's position

void initMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#'; // Randomly generate walls and empty spaces
        }
    }
    playerRow = rand() % ROWS;
    playerCol = rand() % COLS;
    map[playerRow][playerCol] = '@'; // Set player's position
}

void printMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initMap(); // Generate the haunted house map
    printMap(); // Print the map
    
    while (1) {
        char input;
        scanf("%c", &input); // Get player input (w/a/s/d)
        
        int newRow = playerRow;
        int newCol = playerCol;
        
        switch (input) {
            case 'w':
                if (playerRow > 0 && map[playerRow - 1][playerCol]!= '#') {
                    newRow--;
                }
                break;
            case 'a':
                if (playerCol > 0 && map[playerRow][playerCol - 1]!= '#') {
                    newCol--;
                }
                break;
            case's':
                if (playerRow < ROWS - 1 && map[playerRow + 1][playerCol]!= '#') {
                    newRow++;
                }
                break;
            case 'd':
                if (playerCol < COLS - 1 && map[playerRow][playerCol + 1]!= '#') {
                    newCol++;
                }
                break;
            default:
                break;
        }
        
        if (newRow!= playerRow || newCol!= playerCol) {
            map[playerRow][playerCol] = '.'; // Remove player from old position
            map[newRow][newCol] = '@'; // Add player to new position
            playerRow = newRow;
            playerCol = newCol;
        }
        
        printMap(); // Print the updated map
    }
    
    return 0;
}