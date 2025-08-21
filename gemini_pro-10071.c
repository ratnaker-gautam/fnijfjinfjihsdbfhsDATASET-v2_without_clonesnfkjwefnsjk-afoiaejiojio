//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int min(int a, int b, int c) {
    int m = a;
    if (b < m) {
        m = b;
    }
    if (c < m) {
        m = c;
    }
    return m;
}

int levenshtein_distance(const char *s1, const char *s2) {
    int s1len = strlen(s1);
    int s2len = strlen(s2);

    int matrix[s1len + 1][s2len + 1];

    for (int i = 0; i <= s1len; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= s2len; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= s1len; i++) {
        for (int j = 1; j <= s2len; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            matrix[i][j] = min(
                matrix[i - 1][j] + 1,  // deletion
                matrix[i][j - 1] + 1,  // insertion
                matrix[i - 1][j - 1] + cost  // substitution
            );
        }
    }

    return matrix[s1len][s2len];
}

int main() {
    char s1[] = "kitten";
    char s2[] = "sitting";

    int distance = levenshtein_distance(s1, s2);

    printf("The Levenshtein distance between '%s' and '%s' is %d\n", s1, s2, distance);

    return 0;
}