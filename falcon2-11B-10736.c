//Falcon2-11B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function to calculate the Levenshtein distance between two strings
int levenshteinDistance(char *str1, char *str2) {
    // Check for empty strings
    if (str1 == NULL || str2 == NULL)
        return 0;

    // Create a matrix of edit distances
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int distance[MAX_LEN][MAX_LEN];

    // Fill in the matrix
    for (int i = 0; i <= len1; i++) {
        distance[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        distance[0][j] = j;
    }
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            // If the characters match, there are no edits
            if (str1[i-1] == str2[j-1]) {
                distance[i][j] = distance[i-1][j-1];
            } else {
                // Otherwise, choose the minimum of the three possible edits
                int insert = distance[i][j-1] + 1;
                int delete = distance[i-1][j] + 1;
                int substitute = distance[i-1][j-1] + 1;
                distance[i][j] = fmin(fmin(insert, delete), substitute);
            }
        }
    }

    // Return the final answer
    return distance[len1][len2];
}

// Main function
int main() {
    char str1[] = "kitten";
    char str2[] = "sitting";

    int distance = levenshteinDistance(str1, str2);
    printf("Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, distance);

    return 0;
}