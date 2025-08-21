//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

#define MAX_SIZE 100

typedef struct {
    char string[MAX_SIZE];
    int size;
} String;

void init(String* str) {
    str->size = 0;
    str->string[0] = '\0';
}

void append(String* str, char c) {
    if(str->size >= MAX_SIZE) {
        printf("Error: String is full.\n");
        return;
    }

    str->string[str->size++] = c;
    str->string[str->size] = '\0';
}

void print(const String* str) {
    printf("%s\n", str->string);
}

int main() {
    srand(time(NULL));

    String str1, str2;
    init(&str1);
    init(&str2);

    int i;
    for(i = 0; i < 10; ++i) {
        char c = rand() % 26 + 'a';
        append(&str1, c);
    }

    printf("String 1: ");
    print(&str1);

    for(i = 0; i < str1.size; ++i) {
        char c = rand() % 26 + 'a';
        while(c == str1.string[i]) {
            c = rand() % 26 + 'a';
        }
        append(&str2, c);
    }

    printf("String 2: ");
    print(&str2);

    return 0;
}