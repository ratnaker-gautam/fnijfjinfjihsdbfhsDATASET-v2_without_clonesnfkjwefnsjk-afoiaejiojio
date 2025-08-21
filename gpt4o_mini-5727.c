//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
int **createDistanceMatrix(int len1, int len2);
void freeDistanceMatrix(int **matrix, int len1);
int calculateLevenshteinDistance(const char *str1, const char *str2);

int main() {
    char str1[256], str2[256];

    printf("Enter the first string: ");
    if (fgets(str1, sizeof(str1), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }
    str1[strcspn(str1, "\n")] = 0; // Remove newline character

    printf("Enter the second string: ");
    if (fgets(str2, sizeof(str2), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }
    str2[strcspn(str2, "\n")] = 0; // Remove newline character

    int distance = calculateLevenshteinDistance(str1, str2);
    printf("Levenshtein Distance: %d\n", distance);

    return 0;
}

int calculateLevenshteinDistance(const char *str1, const char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    // Guard against invalid lengths
    if (len1 < 0 || len2 < 0) {
        fprintf(stderr, "One of the strings has an invalid length.\n");
        return -1;
    }
    
    // Creating distance matrix
    int **distanceMatrix = createDistanceMatrix(len1 + 1, len2 + 1);
    
    // Initialize the distance matrix
    for (int i = 0; i <= len1; i++) {
        distanceMatrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        distanceMatrix[0][j] = j;
    }

    // Calculating the cost of converting str1 to str2
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int substitutionCost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            int deletion = distanceMatrix[i - 1][j] + 1;
            int insertion = distanceMatrix[i][j - 1] + 1;
            int substitution = distanceMatrix[i - 1][j - 1] + substitutionCost;

            // The minimum of the operations
            distanceMatrix[i][j] = deletion < insertion ? 
                                    (deletion < substitution ? deletion : substitution) : 
                                    (insertion < substitution ? insertion : substitution);
        }
    }

    // Capture the distance
    int result = distanceMatrix[len1][len2];

    // Clean up the distance matrix
    freeDistanceMatrix(distanceMatrix, len1 + 1);
    
    return result;
}

int **createDistanceMatrix(int len1, int len2) {
    int **matrix = malloc(len1 * sizeof(int *));
    if (matrix == NULL) {
        fprintf(stderr, "Memory allocation failed for matrix.\n");
        exit(1);
    }
    
    for (int i = 0; i < len1; i++) {
        matrix[i] = malloc(len2 * sizeof(int));
        if (matrix[i] == NULL) {
            fprintf(stderr, "Memory allocation failed for matrix row.\n");
            freeDistanceMatrix(matrix, i);
            exit(1);
        }
    }
    
    return matrix;
}

void freeDistanceMatrix(int **matrix, int len1) {
    for (int i = 0; i < len1; i++) {
        free(matrix[i]);
    }
    free(matrix);
}