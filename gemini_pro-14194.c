//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: medieval
#include <stdio.h>
#include <string.h>

int levenshtein(const char *s1, const char *s2) {
    int l1 = strlen(s1) + 1;
    int l2 = strlen(s2) + 1;
    int matrix[l1][l2];

    for (int i = 0; i < l1; ++i) {
        matrix[i][0] = i;
    }
    for (int j = 0; j < l2; ++j) {
        matrix[0][j] = j;
    }

    for (int i = 1; i < l1; ++i) {
        for (int j = 1; j < l2; ++j) {
            if (s1[i - 1] == s2[j - 1]) {
                matrix[i][j] = matrix[i - 1][j - 1];
            } else {
                matrix[i][j] = 1 + minima(
                    matrix[i - 1][j],
                    matrix[i][j - 1],
                    matrix[i - 1][j - 1]
                );
            }
        }
    }

    return matrix[l1 - 1][l2 - 1];
}

int minima(int x, int y, int z) {
    if (x < y) {
        if (x < z) {
            return x;
        } else {
            return z;
        }
    } else {
        if (y < z) {
            return y;
        } else {
            return z;
        }
    }
}

int main() {
    char s1[] = "Faire Lady Guinevere";
    char s2[] = "Sir Lancelot";

    int distance = levenshtein(s1, s2);

    printf("Distance between \"%s\" and \"%s\": %d\n", s1, s2, distance);
}