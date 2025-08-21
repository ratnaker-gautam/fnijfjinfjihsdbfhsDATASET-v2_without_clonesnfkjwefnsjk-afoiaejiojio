//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_LENGTH 1000
#define HASH_LENGTH 32
#define BASE 36

typedef struct {
    char *str;
    int len;
    char hash[HASH_LENGTH];
} string_t;

void init_string(string_t *str) {
    str->str = NULL;
    str->len = 0;
    memset(str->hash, 0, HASH_LENGTH);
}

void set_string(string_t *str, char *s) {
    str->str = s;
    str->len = strlen(s);
    int i = 0;
    for (i = 0; i < str->len; i++) {
        char c = tolower(str->str[i]);
        if (isalpha(c)) {
            str->hash[i % HASH_LENGTH] += c - 'a' + 1;
        }
    }
}

int hash_string(string_t *str) {
    int i, j, k;
    int sum = 0;
    for (i = 0; i < str->len; i++) {
        char c = tolower(str->str[i]);
        if (isalpha(c)) {
            sum += str->hash[i % HASH_LENGTH] * (i + 1);
        }
    }
    return sum % BASE;
}

int main() {
    string_t str1, str2;
    init_string(&str1);
    init_string(&str2);

    set_string(&str1, "Hello World!");
    set_string(&str2, "Hello World!");

    int checksum1 = hash_string(&str1);
    int checksum2 = hash_string(&str2);

    printf("Checksum of \"%s\": %d\n", str1.str, checksum1);
    printf("Checksum of \"%s\": %d\n", str2.str, checksum2);

    if (checksum1 == checksum2) {
        printf("Strings are equal\n");
    } else {
        printf("Strings are not equal\n");
    }

    return 0;
}