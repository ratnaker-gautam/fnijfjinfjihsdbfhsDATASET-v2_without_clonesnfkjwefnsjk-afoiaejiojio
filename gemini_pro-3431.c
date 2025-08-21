//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// We all love puns, don't we? This function will calculate the Levenshtein Distance between two strings, with a dash of humor.

int levenshteinDistance(char *str1, char *str2) {

    // Check the obvious case: if strings are identical, distance is 0
    if (strcmp(str1, str2) == 0) {
        printf("Like two peas in a pod, these strings are identical!\n");
        return 0;
    }

    // Get the lengths of the strings
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int distance;

    // If one string is empty, the other string is the distance
    if (len1 == 0) {
        printf("Oops! One string is empty, so distance is the length of the other string.\n");
        return len2;
    } else if (len2 == 0) {
        printf("Oops! One string is empty, so distance is the length of the other string.\n");
        return len1;
    }

    // Create a matrix to store the Levenshtein distances
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column of the matrix
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Calculate the Levenshtein distance for each cell in the matrix
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1; // If characters match, cost is 0. Otherwise, it's 1.
            matrix[i][j] = min(min(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1), matrix[i - 1][j - 1] + cost);
        }
    }

    // And here you have it, the Levenshtein Distance!
    distance = matrix[len1][len2];

    // Based on the distance, here's a witty remark for you!
    if (distance == 0) {
        printf("These strings are twins separated at birth!");
    } else if (distance <= 2) {
        printf("Just like a good joke, these strings are close but not quite there!");
    } else if (distance <= 4) {
        printf("They may not be perfect matches, but they're still in the same ballpark!");
    } else {
        printf("These strings are like ships passing in the night, worlds apart!");
    }

    // Return the Levenshtein distance
    return distance;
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

// Let's test our funny distance calculator!
int main() {

    // A few pairs of strings to test
    char *pairs[][2] = {
        {"kitten", "sitting"},
        {"hello", "jello"},
        {"laughing", "crying"},
        {"apple", "banana"},
        {"12345", "54321"},
    };

    // Loop through each pair of strings and calculate the distance
    for (int i = 0; i < 5; i++) {
        char *str1 = pairs[i][0];
        char *str2 = pairs[i][1];
        printf("Calculating distance between '%s' and '%s': ", str1, str2);
        int distance = levenshteinDistance(str1, str2);
        printf("%d\n", distance);
    }

    return 0;
}