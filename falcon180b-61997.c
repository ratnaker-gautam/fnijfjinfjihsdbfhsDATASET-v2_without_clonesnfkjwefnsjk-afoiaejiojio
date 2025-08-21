//Falcon-180B DATASET v1.0 Category: Memory management ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int size;
    char *data;
} string_t;

void init_string(string_t *str, int size) {
    str->size = size;
    str->data = (char*)malloc(size * sizeof(char));
    if (str->data == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    memset(str->data, '\0', size);
}

void set_string(string_t *str, char *value) {
    strncpy(str->data, value, str->size);
}

void print_string(string_t *str) {
    printf("%s\n", str->data);
}

void free_string(string_t *str) {
    free(str->data);
    str->data = NULL;
    str->size = 0;
}

int main() {
    string_t str1, str2;

    init_string(&str1, MAX_SIZE);
    set_string(&str1, "Hello, world!");
    print_string(&str1);

    init_string(&str2, 10);
    set_string(&str2, "C programming");
    print_string(&str2);

    free_string(&str1);
    free_string(&str2);

    return 0;
}