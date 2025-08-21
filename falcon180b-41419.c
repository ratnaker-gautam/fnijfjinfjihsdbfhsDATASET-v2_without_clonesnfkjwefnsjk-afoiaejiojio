//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int size;
} String;

void init(String* s) {
    s->size = 0;
    s->data[0] = '\0';
}

void append(String* s, char c) {
    if (s->size >= MAX_SIZE - 1) {
        printf("Error: String is full.\n");
        return;
    }
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}

int search(String* s, char* pattern) {
    int i, j, k;
    int n = strlen(pattern);
    for (i = 0; i <= s->size - n; i++) {
        for (j = 0, k = i; j < n && s->data[k] == pattern[j]; j++, k++) {
            if (j == n - 1) {
                return i;
            }
        }
    }
    return -1;
}

int main() {
    String s;
    init(&s);
    append(&s, 'a');
    append(&s, 'b');
    append(&s, 'c');
    append(&s, 'd');
    append(&s, 'e');
    int index = search(&s, "bc");
    if (index!= -1) {
        printf("Found pattern at index %d\n", index);
    } else {
        printf("Pattern not found.\n");
    }
    return 0;
}