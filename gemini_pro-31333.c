//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: random
#include <stdio.h>
#include <stdlib.h>

int main() {
    int m, n;
    printf("Enter the number of rows and columns of the matrix: ");
    scanf("%d %d", &m, &n);

    int matrix[m][n];
    printf("Enter the elements of the matrix:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    printf("The entered matrix is:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    int choice;
    printf("Enter your choice:\n");
    printf("1. Find the sum of all elements\n");
    printf("2. Find the average of all elements\n");
    printf("3. Find the maximum element\n");
    printf("4. Find the minimum element\n");
    printf("5. Exit\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            int sum = 0;
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    sum += matrix[i][j];
                }
            }
            printf("The sum of all elements is %d\n", sum);
            break;
        case 2:
            float avg = 0;
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    avg += matrix[i][j];
                }
            }
            avg /= (m * n);
            printf("The average of all elements is %f\n", avg);
            break;
        case 3:
            int max = matrix[0][0];
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    if (matrix[i][j] > max) {
                        max = matrix[i][j];
                    }
                }
            }
            printf("The maximum element is %d\n", max);
            break;
        case 4:
            int min = matrix[0][0];
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    if (matrix[i][j] < min) {
                        min = matrix[i][j];
                    }
                }
            }
            printf("The minimum element is %d\n", min);
            break;
        case 5:
            printf("Exiting the program...\n");
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}