//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    char str[MAX_SIZE];
    int len;
} String;

void initString(String* str) {
    str->len = 0;
}

void appendChar(String* str, char c) {
    str->str[str->len] = c;
    str->len++;
}

void printString(String str) {
    printf("String: %s, Length: %d\n", str.str, str.len);
}

int levenshteinDistance(String str1, String str2) {
    int d[str1.len + 1][str2.len + 1];

    for (int i = 0; i <= str1.len; i++) {
        d[i][0] = i;
    }

    for (int j = 0; j <= str2.len; j++) {
        d[0][j] = j;
    }

    for (int i = 1; i <= str1.len; i++) {
        for (int j = 1; j <= str2.len; j++) {
            if (str1.str[i - 1] == str2.str[j - 1]) {
                d[i][j] = d[i - 1][j - 1];
            } else {
                d[i][j] = 1 + min(min(d[i - 1][j], d[i][j - 1]), d[i - 1][j - 1]);
            }
        }
    }

    return d[str1.len][str2.len];
}

int min(int a, int b) {
    if (a < b) {
        return a;
    }
    return b;
}

int main() {
    String str1, str2;

    initString(&str1);
    initString(&str2);

    appendChar(&str1, 'a');
    appendChar(&str1, 'b');
    appendChar(&str1, 'c');

    appendChar(&str2, 'b');
    appendChar(&str2, 'a');
    appendChar(&str2, 'c');

    printString(str1);
    printString(str2);

    printf("Levenshtein Distance: %d\n", levenshteinDistance(str1, str2));

    return 0;
}