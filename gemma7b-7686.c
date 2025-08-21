//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

void main() {
    // Allocate memory for a 2D array
    int **arr = (int**)malloc(5 * sizeof(int*));
    for (int i = 0; i < 5; i++) {
        arr[i] = (int*)malloc(10 * sizeof(int));
    }

    // Initialize the array
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            arr[i][j] = 0;
        }
    }

    // Read data from a file
    FILE* file = fopen("data.txt", "r");
    if (file) {
        // Loop over the file lines
        char line[1024];
        while (fgets(line, 1024, file) != NULL) {
            // Extract the data from the line
            char* token = strtok(line, ",");
            while (token) {
                // Convert the token to an integer
                int value = atoi(token);
                // Store the value in the array
                arr[0][0] = value;
                token = strtok(NULL, ",");
            }
        }
    }

    // Calculate statistics
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            sum += arr[i][j];
        }
    }
    double average = (double)sum / (5 * 10);

    // Print the results
    printf("The sum of the elements in the array is: %d\n", sum);
    printf("The average of the elements in the array is: %.2lf\n", average);

    // Free the memory
    for (int i = 0; i < 5; i++) {
        free(arr[i]);
    }
    free(arr);

    return 0;
}