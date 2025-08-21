//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    int dist[length1 + 1][length2 + 1];

    for (int i = 0; i <= length1; i++) {
        for (int j = 0; j <= length2; j++) {
            if (i == 0)
                dist[i][j] = j;
            else if (j == 0)
                dist[i][j] = i;
            else if (str1[i - 1] == str2[j - 1])
                dist[i][j] = dist[i - 1][j - 1];
            else
                dist[i][j] = 1 + min(dist[i - 1][j], dist[i][j - 1], dist[i - 1][j - 1]);
        }
    }

    return dist[length1][length2];
}

int main() {
    char str1[MAX_LENGTH], str2[MAX_LENGTH];
    int length1, length2;

    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0';
    length1 = strlen(str1);

    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';
    length2 = strlen(str2);

    int distance = levenshtein_distance(str1, str2, length1, length2);

    printf("Levenshtein Distance: %d\n", distance);

    return 0;
}