//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 20

// Function prototypes
void generate_map(char map[MAX_ROWS][MAX_COLS]);
void print_map(char map[MAX_ROWS][MAX_COLS]);

int main() {
    srand(time(NULL));

    char map[MAX_ROWS][MAX_COLS];
    generate_map(map);
    print_map(map);

    return 0;
}

// Function to generate a random post-apocalyptic map
void generate_map(char map[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            map[i][j] = rand() % 4;
        }
    }
}

// Function to print the map in a post-apocalyptic style
void print_map(char map[MAX_ROWS][MAX_COLS]) {
    printf("+----+----+----+----+\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        printf("|");
        for (int j = 0; j < MAX_COLS; j++) {
            switch (map[i][j]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("*");
                    break;
                case 2:
                    printf("#");
                    break;
                case 3:
                    printf("@");
                    break;
            }
        }
        printf("|\n");
        printf("+----+----+----+----+\n");
    }
}