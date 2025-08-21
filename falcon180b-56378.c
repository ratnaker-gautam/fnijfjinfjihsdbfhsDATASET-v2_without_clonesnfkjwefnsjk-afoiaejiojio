//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int levenshtein_distance(char* s1, char* s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    int distance[MAX_LENGTH][MAX_LENGTH];
    int i, j;

    // Initialize distance matrix
    for (i = 0; i <= len1; i++) {
        distance[i][0] = i;
    }
    for (j = 0; j <= len2; j++) {
        distance[0][j] = j;
    }

    // Calculate Levenshtein distance
    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            if (tolower(s1[i-1]) == tolower(s2[j-1])) {
                distance[i][j] = distance[i-1][j-1];
            } else {
                distance[i][j] = 1 + (distance[i-1][j] > distance[i][j-1])? distance[i-1][j] : distance[i][j-1];
            }
        }
    }

    return distance[len1][len2];
}

int main() {
    char string1[MAX_LENGTH];
    char string2[MAX_LENGTH];

    printf("Enter string 1: ");
    fgets(string1, MAX_LENGTH, stdin);
    printf("Enter string 2: ");
    fgets(string2, MAX_LENGTH, stdin);

    int distance = levenshtein_distance(string1, string2);

    printf("Levenshtein distance between '%s' and '%s': %d\n", string1, string2, distance);

    return 0;
}