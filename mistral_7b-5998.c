//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define constants
#define MAX_LENGTH 101
#define DRAGON_SIZE 5

// Define function prototypes
void print_matrix(int matrix[MAX_LENGTH][MAX_LENGTH]);
int min_distance(int a, int b, int c);

int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];
    int distance;

    printf("Welcome to The Levenshtein Dragon!\n");
    printf("Enter the first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    str1[strcspn(str1, "\n")] = '\0'; // Remove newline character

    printf("Enter the second string: ");
    fgets(str2, MAX_LENGTH, stdin);
    str2[strcspn(str2, "\n")] = '\0'; // Remove newline character

    printf("Comparing '%s' and '%s'...\n", str1, str2);

    // Initialize matrix with first characters
    int matrix[MAX_LENGTH][MAX_LENGTH];
    for (int i = 0; i < MAX_LENGTH; i++) {
        matrix[0][i] = i;
    }
    for (int j = 0; j < MAX_LENGTH; j++) {
        matrix[j][0] = j;
    }
    matrix[0][0] = 0;

    // Fill the rest of the matrix
    for (int i = 1; i <= strlen(str1); i++) {
        for (int j = 1; j <= strlen(str2); j++) {
            if (tolower(str1[i - 1]) == tolower(str2[j - 1])) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = 1 + min(matrix[i - 1][j], matrix[i][j - 1], matrix[i - 1][j - 1]);
            }
        }
    }

    distance = matrix[strlen(str1)][strlen(str2)];

    printf("The Levenshtein Distance between '%s' and '%s' is %d.\n", str1, str2, distance);

    print_matrix(matrix);

    return 0;
}

// Helper function to print the matrix
void print_matrix(int matrix[MAX_LENGTH][MAX_LENGTH]) {
    printf("\nThe Levenshtein Matrix:\n");
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Helper function to find the minimum of three integers
int min(int a, int b, int c) {
    int min = a;

    if (b < min) {
        min = b;
    }

    if (c < min) {
        min = c;
    }

    return min;
}