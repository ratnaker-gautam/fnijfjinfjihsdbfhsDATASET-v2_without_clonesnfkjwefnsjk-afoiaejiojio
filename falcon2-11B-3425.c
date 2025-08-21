//Falcon2-11B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: thoughtful
#include <stdio.h>
#include <string.h>

// Function to calculate the Levenshtein distance between two strings
int levenshteinDistance(char* str1, char* str2) {
    int m = strlen(str1);
    int n = strlen(str2);

    // Initialize a 2D array to store the distances
    int** dp = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++) {
        dp[i] = (int*)malloc(n * sizeof(int));
    }

    // Set the initial values of the array
    for (int i = 0; i < m; i++) {
        dp[i][0] = i;
    }
    for (int j = 0; j < n; j++) {
        dp[0][j] = j;
    }

    // Calculate the distances for the remaining cells
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            int delete = dp[i - 1][j] + 1;
            int insert = dp[i][j - 1] + 1;
            int replace = dp[i - 1][j - 1] + (str1[i - 1]!= str2[j - 1]);
            dp[i][j] = delete < insert? delete : insert;
            dp[i][j] = dp[i][j] < replace? dp[i][j] : replace;
        }
    }

    // Free the allocated memory
    for (int i = 0; i < m; i++) {
        free(dp[i]);
    }
    free(dp);

    return dp[m - 1][n - 1];
}

int main() {
    char str1[] = "kitten";
    char str2[] = "sitting";
    int distance = levenshteinDistance(str1, str2);
    printf("Levenshtein distance: %d\n", distance);

    return 0;
}