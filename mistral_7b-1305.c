//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000

int min(int a, int b, int c) {
    if (a <= b && a <= c)
        return a;
    if (b <= a && b <= c)
        return b;
    return c;
}

int levenshtein_distance(const char *str1, const char *str2, int length1, int length2) {
    int matrix[length1 + 1][length2 + 1];

    for (int i = 0; i <= length1; ++i) {
        for (int j = 0; j <= length2; ++j) {
            if (i == 0)
                matrix[i][j] = j;
            else if (j == 0)
                matrix[i][j] = i;
            else if (str1[i - 1] == str2[j - 1])
                matrix[i][j] = matrix[i - 1][j - 1];
            else
                matrix[i][j] = 1 + min(matrix[i - 1][j], matrix[i][j - 1], matrix[i - 1][j - 1]);
        }
    }

    return matrix[length1][length2];
}

int main(void) {
    char string1[MAX_STRING_LENGTH];
    char string2[MAX_STRING_LENGTH];

    printf("Enter first string: ");
    fgets(string1, sizeof(string1), stdin);
    string1[strcspn(string1, "\n")] = '\0';

    printf("Enter second string: ");
    fgets(string2, sizeof(string2), stdin);
    string2[strcspn(string2, "\n")] = '\0';

    int length1 = strlen(string1);
    int length2 = strlen(string2);

    int distance = levenshtein_distance(string1, string2, length1, length2);

    printf("Levenshtein distance between '%s' and '%s': %d\n", string1, string2, distance);

    return EXIT_SUCCESS;
}