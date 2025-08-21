//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

int main() {
    int n;
    scanf("%d", &n);

    // Initialize a 2D array to store the results
    int arr[n][n];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            arr[i][j] = 0;
        }
    }

    // Populate the array with the values of the form a^b
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            arr[i][j] = pow(i, j);
        }
    }

    // Perform arithmetic operations on the array
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                arr[i][j] = arr[i][j] + 1;
            } else if (i < j) {
                arr[i][j] = MIN(arr[i][j], arr[i + 1][j - 1] + 1);
            } else {
                arr[i][j] = MAX(arr[i][j], arr[i - 1][j + 1] + 1);
            }
        }
    }

    // Print the results
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    return 0;
}