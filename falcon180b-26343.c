//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: accurate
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
        printf("Error: string is full\n");
        exit(1);
    }
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}

void print(String s) {
    printf("%s", s.data);
}

int search(String haystack, String needle) {
    int i, j;
    for (i = 0; i <= haystack.size - needle.size; i++) {
        for (j = 0; j < needle.size; j++) {
            if (haystack.data[i + j]!= needle.data[j]) {
                break;
            }
        }
        if (j == needle.size) {
            return i;
        }
    }
    return -1;
}

int main() {
    String haystack, needle;
    init(&haystack);
    init(&needle);

    append(&haystack, 'a');
    append(&haystack, 'b');
    append(&haystack, 'c');
    append(&haystack, 'd');
    append(&haystack, 'e');

    append(&needle, 'c');
    append(&needle, 'd');
    append(&needle, 'e');

    int result = search(haystack, needle);

    if (result == -1) {
        printf("Needle not found\n");
    } else {
        printf("Needle found at position %d\n", result);
    }

    return 0;
}