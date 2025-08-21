//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int size;
} String;

void init(String *str) {
    str->size = 0;
    str->data[0] = '\0';
}

void append(String *str, char c) {
    if (str->size >= MAX_SIZE - 1) {
        printf("Error: String is full.\n");
        return;
    }

    str->data[str->size++] = c;
    str->data[str->size] = '\0';
}

void print(String str) {
    printf("%s", str.data);
}

int main() {
    String str1, str2;

    init(&str1);
    init(&str2);

    append(&str1, 'H');
    append(&str1, 'e');
    append(&str1, 'l');
    append(&str1, 'l');
    append(&str1, 'o');

    append(&str2, 'W');
    append(&str2, 'o');
    append(&str2, 'r');
    append(&str2, 'l');
    append(&str2, 'd');

    printf("String 1: ");
    print(str1);
    printf("\n");

    printf("String 2: ");
    print(str2);
    printf("\n");

    return 0;
}