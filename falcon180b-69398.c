//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: careful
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
        printf("Error: string is full.\n");
        return;
    }
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}

void print(String s) {
    printf("%s", s.data);
}

int search(String s, char* pattern) {
    int n = strlen(pattern);
    int m = s.size;
    int i = 0;
    while (i <= m - n) {
        int j;
        for (j = 0; j < n && s.data[i + j] == pattern[j]; j++) {
            ;
        }
        if (j == n) {
            return i;
        }
        i++;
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
    int index = search(s, "bc");
    if (index!= -1) {
        printf("Found at index %d\n", index);
    } else {
        printf("Not found\n");
    }
    return 0;
}