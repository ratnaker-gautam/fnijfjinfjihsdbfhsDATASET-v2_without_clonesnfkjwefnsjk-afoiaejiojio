//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: high level of detail
#include <stdio.h>
#include <math.h>

int main() {
    int rows = 100;
    int cols = 100;
    int i, j, k;

    // Create a 2D array to store the fractal
    int fractal[rows][cols];

    // Fill the fractal with the first iteration of the fractal pattern
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            fractal[i][j] = 0;
        }
    }

    // Iterate through the fractal and calculate the next iteration
    for (k = 0; k < 5; k++) {
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                int sum = 0;
                int x = i - 1;
                int y = j - 1;

                // Calculate the sum of the squares of the values in the 3x3 window around the current cell
                for (int r = -1; r <= 1; r++) {
                    for (int c = -1; c <= 1; c++) {
                        if (r == 0 && c == 0)
                            continue;
                        sum += pow(fractal[i + r][j + c], 2);
                    }
                }

                // Calculate the new value for the current cell
                fractal[i][j] = 255 * (sum / 9);
            }
        }
    }

    // Display the fractal
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%d ", fractal[i][j]);
        }
        printf("\n");
    }

    return 0;
}