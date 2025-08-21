//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define the grid
    int grid[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    // Define the numbers
    int numbers[] = {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
        26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48,
        49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
        72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94,
        95, 96, 97, 98, 99, 100
    };

    // Generate a random number
    int randomNumber = numbers[rand() % 100];

    // Print the grid
    printf("BINGO\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Update the grid
    grid[0][0] = randomNumber;
    grid[0][1] = randomNumber;
    grid[0][2] = randomNumber;
    grid[0][3] = randomNumber;
    grid[0][4] = randomNumber;

    grid[1][0] = randomNumber;
    grid[1][1] = randomNumber;
    grid[1][2] = randomNumber;
    grid[1][3] = randomNumber;
    grid[1][4] = randomNumber;

    grid[2][0] = randomNumber;
    grid[2][1] = randomNumber;
    grid[2][2] = randomNumber;
    grid[2][3] = randomNumber;
    grid[2][4] = randomNumber;

    grid[3][0] = randomNumber;
    grid[3][1] = randomNumber;
    grid[3][2] = randomNumber;
    grid[3][3] = randomNumber;
    grid[3][4] = randomNumber;

    grid[4][0] = randomNumber;
    grid[4][1] = randomNumber;
    grid[4][2] = randomNumber;
    grid[4][3] = randomNumber;
    grid[4][4] = randomNumber;

    // Print the updated grid
    printf("BINGO\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}