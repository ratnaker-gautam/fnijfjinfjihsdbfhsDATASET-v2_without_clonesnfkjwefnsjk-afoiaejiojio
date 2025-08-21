//Falcon-180B DATASET v1.0 Category: Recursive ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a random string of characters
void rand_str(int len) {
    char str[len];
    for (int i = 0; i < len; i++) {
        str[i] = rand() % 26 + 'a';
    }
    printf("%s\n", str);
}

// Recursive function to print a pattern of stars
void print_pattern(int n) {
    if (n == 0) {
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("*");
    }
    printf("\n");
    print_pattern(n - 1);
}

// Function to generate a random maze
void generate_maze(int rows, int cols) {
    int maze[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = rand_num(0, 1);
        }
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 1) {
                if (i > 0 && maze[i - 1][j] == 1) {
                    maze[i][j] = rand_num(0, 1);
                }
                if (j > 0 && maze[i][j - 1] == 1) {
                    maze[i][j] = rand_num(0, 1);
                }
            }
        }
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Generate a random number between 1 and 10
    int num = rand_num(1, 10);
    printf("You have been assigned the number %d.\n", num);

    // Generate a random string of length 10
    rand_str(10);

    // Print a pattern of stars
    int n = rand_num(1, 10);
    printf("Here is a pattern of %d stars:\n", n);
    print_pattern(n);

    // Generate a random maze
    int rows = rand_num(5, 10);
    int cols = rand_num(5, 10);
    printf("Here is a random maze with %d rows and %d columns:\n", rows, cols);
    generate_maze(rows, cols);

    return 0;
}