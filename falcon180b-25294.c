//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STRING_LEN 1000
#define MAX_NUM_STRINGS 10000
#define MAX_NUM_CHARS 100

typedef struct {
    char string[MAX_STRING_LEN];
    int length;
} String;

void init_string(String *str) {
    str->length = 0;
    str->string[0] = '\0';
}

void add_char(String *str, char c) {
    if (str->length >= MAX_STRING_LEN - 1) {
        printf("Error: string is too long\n");
        exit(1);
    }
    str->string[str->length++] = c;
    str->string[str->length] = '\0';
}

void add_string(String *str, char *other_str) {
    int other_len = strlen(other_str);
    if (str->length + other_len >= MAX_STRING_LEN - 1) {
        printf("Error: string is too long\n");
        exit(1);
    }
    strcat(str->string, other_str);
    str->length += other_len;
}

void print_string(String str) {
    printf("%s\n", str.string);
}

int main() {
    String s1, s2, s3;
    init_string(&s1);
    init_string(&s2);
    init_string(&s3);

    for (int i = 0; i < MAX_NUM_CHARS; i++) {
        add_char(&s1, 'a' + i % 26);
        add_char(&s2, 'b' + i % 26);
    }

    add_string(&s3, s1.string);
    add_string(&s3, s2.string);

    print_string(s1);
    print_string(s2);
    print_string(s3);

    return 0;
}