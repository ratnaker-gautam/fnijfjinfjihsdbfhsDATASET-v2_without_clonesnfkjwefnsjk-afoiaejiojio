//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

/*
 * Function to calculate the Levenshtein distance between two strings.
 * Returns the distance as an integer.
 */
int levenshtein_distance(const char* str1, const char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int distance[MAX_LENGTH][MAX_LENGTH];

    // Initialize the distance matrix
    for (int i = 0; i <= len1; i++) {
        for (int j = 0; j <= len2; j++) {
            if (i == 0) {
                distance[i][j] = j;
            } else if (j == 0) {
                distance[i][j] = i;
            } else if (str1[i-1] == str2[j-1]) {
                distance[i][j] = distance[i-1][j-1];
            } else {
                distance[i][j] = 1 + (distance[i-1][j] > distance[i][j-1])? distance[i-1][j] : distance[i][j-1];
            }
        }
    }

    return distance[len1][len2];
}

int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];

    // Get the two strings from the user
    printf("Enter first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    printf("Enter second string: ");
    fgets(str2, MAX_LENGTH, stdin);

    // Calculate the Levenshtein distance
    int distance = levenshtein_distance(str1, str2);

    // Print the result
    printf("Levenshtein distance: %d\n", distance);

    return 0;
}