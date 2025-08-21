//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function prototypes for artistic flair
void drawLine(const char* str);
int min(int a, int b, int c);
void calculateLevenshteinDistance(const char* str1, const char* str2, int len1, int len2);
void printMatrix(int** matrix, int len1, int len2);

int main() {
    char str1[MAX_LEN], str2[MAX_LEN];

    // Draw the introduction
    drawLine("Welcome to the Levenshtein Distance Calculator!");
    printf("Please enter the first string: ");
    fgets(str1, MAX_LEN, stdin);
    // Remove newline character if exists
    str1[strcspn(str1, "\n")] = 0;

    drawLine("Now, please enter the second string: ");
    printf("Please enter the second string: ");
    fgets(str2, MAX_LEN, stdin);
    str2[strcspn(str2, "\n")] = 0;

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    // Now we delve into the matrix realm
    calculateLevenshteinDistance(str1, str2, len1, len2);

    return 0;
}

void drawLine(const char* str) {
    printf("\n");
    for (int i = 0; i < strlen(str) + 4; i++) {
        printf("~");
    }
    printf("\n~ %s ~\n", str);
    for (int i = 0; i < strlen(str) + 4; i++) {
        printf("~");
    }
    printf("\n");
}

int min(int a, int b, int c) {
    if (a < b) {
        return (a < c) ? a : c;
    } else {
        return (b < c) ? b : c;
    }
}

void calculateLevenshteinDistance(const char* str1, const char* str2, int len1, int len2) {
    // Create matrix
    int** matrix = (int**)malloc((len1 + 1) * sizeof(int*));
    for (int i = 0; i <= len1; i++) {
        matrix[i] = (int*)malloc((len2 + 1) * sizeof(int));
    }

    // Initialize the matrix
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Fill the matrix with the Levenshtein distance values
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            matrix[i][j] = min(matrix[i - 1][j] + 1,     // deletion
                               matrix[i][j - 1] + 1,     // insertion
                               matrix[i - 1][j - 1] + cost); // substitution
        }
    }

    // Display the matrix
    printMatrix(matrix, len1, len2);

    // The distance is found at the bottom-right of the matrix
    printf("\nThe Levenshtein distance between '%s' and '%s' is: %d\n", str1, str2, matrix[len1][len2]);

    // Free allocated memory
    for (int i = 0; i <= len1; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void printMatrix(int** matrix, int len1, int len2) {
    printf("\nDistance Matrix:\n");
    for (int i = 0; i <= len1; i++) {
        for (int j = 0; j <= len2; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}