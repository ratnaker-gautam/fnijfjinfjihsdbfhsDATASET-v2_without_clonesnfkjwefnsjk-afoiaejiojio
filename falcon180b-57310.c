//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

int matrix[MAX_LENGTH][MAX_LENGTH];

void init_matrix() {
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            matrix[i][j] = i + j;
        }
    }
}

int get_distance(char* str1, char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 > MAX_LENGTH || len2 > MAX_LENGTH) {
        printf("Error: Strings are too long.\n");
        return -1;
    }

    int distance = matrix[len1][len2];

    if (distance == -1) {
        printf("Error: Distance not calculated.\n");
        return -1;
    }

    return distance;
}

void print_matrix() {
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init_matrix();
    print_matrix();

    char str1[MAX_LENGTH] = "kitten";
    char str2[MAX_LENGTH] = "sitting";

    int distance = get_distance(str1, str2);

    if (distance == -1) {
        return 1;
    }

    printf("Levenshtein distance between '%s' and '%s': %d\n", str1, str2, distance);

    return 0;
}