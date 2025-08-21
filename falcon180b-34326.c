//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char data[MAX_SIZE];
    int size;
} String;

void init_string(String *s) {
    s->size = 0;
    s->data[0] = '\0';
}

void append_char(String *s, char c) {
    if (s->size >= MAX_SIZE) {
        printf("Error: String overflow\n");
        exit(1);
    }
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}

void print_string(const String *s) {
    printf("%s", s->data);
}

int main() {
    String input_string, search_string;
    char c;

    init_string(&input_string);
    init_string(&search_string);

    printf("Enter input string: ");
    while ((c = getchar())!= '\n') {
        append_char(&input_string, c);
    }

    printf("Enter search string: ");
    while ((c = getchar())!= '\n') {
        append_char(&search_string, c);
    }

    int i = 0;
    while (i <= input_string.size - search_string.size) {
        int j = 0;
        while (j < search_string.size && input_string.data[i + j] == search_string.data[j]) {
            j++;
        }
        if (j == search_string.size) {
            print_string(&input_string);
            printf("Found at position %d\n", i);
            return 0;
        }
        i++;
    }
    printf("Not found\n");
    return 0;
}