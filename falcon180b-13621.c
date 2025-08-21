//Falcon-180B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *str;
    int len;
} string;

void init_string(string *s, char *str) {
    s->str = str;
    s->len = strlen(str);
}

int levenshtein_distance(string s1, string s2) {
    int i, j, k, cost;
    int **matrix;
    int len1 = s1.len;
    int len2 = s2.len;

    matrix = (int **)malloc(sizeof(int *) * (len1 + 1));
    for (i = 0; i <= len1; i++) {
        matrix[i] = (int *)malloc(sizeof(int) * (len2 + 1));
        for (j = 0; j <= len2; j++) {
            matrix[i][j] = 0;
        }
    }

    for (i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }

    for (j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (i = 1; i <= len1; i++) {
        for (j = 1; j <= len2; j++) {
            if (s1.str[i-1] == s2.str[j-1]) {
                matrix[i][j] = matrix[i-1][j-1];
            } else {
                matrix[i][j] = matrix[i-1][j] + 1;
                matrix[i][j] = matrix[i][j-1] + 1;
                matrix[i][j] = matrix[i-1][j-1] + 1;
            }
        }
    }

    return matrix[len1][len2];
}

int main() {
    string s1, s2;
    int distance;

    init_string(&s1, "kitten");
    init_string(&s2, "sitting");

    distance = levenshtein_distance(s1, s2);

    printf("The Levenshtein distance between 'kitten' and'sitting' is %d\n", distance);

    return 0;
}