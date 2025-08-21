//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a 3x3 matrix
    int matrix[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    
    // Print the matrix
    printf("Original Matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    // Calculate the sum of each row
    int sum[3];
    for (int i = 0; i < 3; i++) {
        int row_sum = 0;
        for (int j = 0; j < 3; j++) {
            row_sum += matrix[i][j];
        }
        sum[i] = row_sum;
    }
    
    // Print the sum of each row
    printf("Sum of each row:\n");
    for (int i = 0; i < 3; i++) {
        printf("Row %d: %d\n", i + 1, sum[i]);
    }
    
    // Calculate the mean of each row
    int mean[3];
    for (int i = 0; i < 3; i++) {
        mean[i] = sum[i] / 3;
    }
    
    // Print the mean of each row
    printf("Mean of each row:\n");
    for (int i = 0; i < 3; i++) {
        printf("Row %d: %.2f\n", i + 1, mean[i]);
    }
    
    // Calculate the standard deviation of each row
    int std_dev[3];
    for (int i = 0; i < 3; i++) {
        int row_sum_sq = 0;
        int mean_sq = 0;
        int mean_sq_diff = 0;
        
        for (int j = 0; j < 3; j++) {
            row_sum_sq += matrix[i][j] * matrix[i][j];
        }
        mean_sq = sum[i] * sum[i];
        
        for (int j = 0; j < 3; j++) {
            mean_sq_diff += (matrix[i][j] - mean[i]) * (matrix[i][j] - mean[i]);
        }
        std_dev[i] = sqrt(mean_sq_diff / (3 - 1));
    }
    
    // Print the standard deviation of each row
    printf("Standard deviation of each row:\n");
    for (int i = 0; i < 3; i++) {
        printf("Row %d: %.2f\n", i + 1, std_dev[i]);
    }
    
    return 0;
}