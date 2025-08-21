//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char data[MAX_SIZE];
    int size;
} String;

void init(String* s) {
    s->size = 0;
    s->data[0] = '\0';
}

void append(String* s, char c) {
    if (s->size >= MAX_SIZE) {
        printf("Error: String is full.\n");
        return;
    }
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}

void print(String s) {
    printf("%s", s.data);
}

int main() {
    String text, pattern;
    init(&text);
    init(&pattern);

    printf("Enter the text: ");
    fgets(text.data, MAX_SIZE, stdin);

    printf("Enter the pattern: ");
    fgets(pattern.data, MAX_SIZE, stdin);

    int n = strlen(pattern.data);
    int m = strlen(text.data);

    int j = 0;
    for (int i = 0; i < m - n + 1; i++) {
        while (j < n && pattern.data[j]!= text.data[i + j]) {
            j = 0;
            i++;
        }
        if (j == n) {
            printf("Pattern found at position %d.\n", i);
        }
        j++;
    }

    return 0;
}