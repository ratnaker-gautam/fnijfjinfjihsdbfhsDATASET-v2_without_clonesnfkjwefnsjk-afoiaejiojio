//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define TRUE 1
#define FALSE 0

typedef struct {
    char *data;
    int size;
    int capacity;
} string;

void string_init(string *s) {
    s->data = malloc(MAX_SIZE * sizeof(char));
    s->size = 0;
    s->capacity = MAX_SIZE;
}

void string_free(string *s) {
    free(s->data);
}

void string_append(string *s, char c) {
    if (s->size == s->capacity) {
        s->capacity *= 2;
        s->data = realloc(s->data, s->capacity * sizeof(char));
    }
    s->data[s->size++] = c;
}

int string_search(string *s, char *pattern) {
    int i = 0, j = 0;
    int n = strlen(pattern);
    int m = s->size;
    int **next = malloc(sizeof(int *) * m);
    int **fail = malloc(sizeof(int *) * m);
    int k = 0;

    next[0] = -1;
    fail[0] = -1;

    while (i < n) {
        if (j == 0 || pattern[i]!= pattern[j]) {
            j = next[j];
        }
        next[++i] = ++j;
    }

    k = 0;
    i = 0;
    while (i < m) {
        if (j == 0 || s->data[i]!= pattern[j]) {
            if (j > 0) {
                j = fail[j];
            } else {
                i++;
            }
        } else {
            i++;
            j++;
        }
        if (j == n) {
            printf("Pattern found at position %d\n", i - n + 1);
            return TRUE;
        }
        fail[++k] = j;
    }

    printf("Pattern not found\n");
    return FALSE;
}

int main() {
    string s;
    string_init(&s);

    char *pattern = "abcdefghijklmnopqrstuvwxyz";
    int size = strlen(pattern);

    for (int i = 0; i < size; i++) {
        string_append(&s, pattern[i]);
    }

    string_search(&s, pattern);

    string_free(&s);

    return 0;
}