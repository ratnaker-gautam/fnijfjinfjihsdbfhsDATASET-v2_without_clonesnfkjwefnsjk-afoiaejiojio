//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int min(int a, int b, int c) {
    if (a <= b && a <= c)
        return a;
    else if (b <= a && b <= c)
        return b;
    else
        return c;
}

int levenshtein_distance(char *str1, char *str2, int length1, int length2) {
    int matrix[length1 + 1][length2 + 1];

    for (int i = 0; i <= length1; i++) {
        matrix[i][0] = i;
    }

    for (int j = 0; j <= length2; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= length1; i++) {
        for (int j = 1; j <= length2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            matrix[i][j] = min(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1, matrix[i - 1][j - 1] + cost);
        }
    }

    return matrix[length1][length2];
}

int main() {
    char str1[MAX_LENGTH], str2[MAX_LENGTH];
    int length1, length2;

    printf("Enter first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    str1[strcspn(str1, "\n")] = '\0';
    length1 = strlen(str1);

    printf("Enter second string: ");
    fgets(str2, MAX_LENGTH, stdin);
    str2[strcspn(str2, "\n")] = '\0';
    length2 = strlen(str2);

    int distance = levenshtein_distance(str1, str2, length1, length2);

    printf("Levenshtein Distance: %d\n", distance);

    return 0;
}