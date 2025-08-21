//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 101

void die(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

int levenshtein(const char *str1, const char *str2, int len1, int len2) {
    int d[len1 + 1][len2 + 1];

    memset(d, 0, sizeof(d));

    for (int i = 0; i <= len1; i++)
        d[i][0] = i;

    for (int j = 0; j <= len2; j++)
        d[0][j] = j;

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;

            d[i][j] = min(min(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
        }
    }

    return d[len1][len2];
}

int main() {
    char str1[MAX_LEN], str2[MAX_LEN];
    int len1, len2;

    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    len1 = strlen(str1) - 1;
    str1[len1] = '\0'; // Remove newline character

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    len2 = strlen(str2) - 1;
    str2[len2] = '\0'; // Remove newline character

    int dist = levenshtein(str1, str2, len1, len2);

    printf("Levenshtein Distance: %d\n", dist);

    return 0;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}