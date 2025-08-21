//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LENGTH 100
#define MAX_NUM_STRINGS 100

void generate_random_string(char *string, int length) {
    const char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    char *ptr = string;
    for (int i = 0; i < length; i++) {
        *ptr++ = valid_chars[rand() % strlen(valid_chars)];
    }
    *ptr = '\0';
}

void reverse_string(char *string) {
    char *ptr = string;
    char *end = string + strlen(string) - 1;
    while (ptr < end) {
        char temp = *ptr;
        *ptr++ = *end;
        *end-- = temp;
    }
}

void capitalize_string(char *string) {
    char *ptr = string;
    while (*ptr!= '\0') {
        if (isalpha(*ptr)) {
            *ptr = toupper(*ptr);
        }
        ptr++;
    }
}

int main() {
    srand(time(NULL));

    char strings[MAX_NUM_STRINGS][MAX_STRING_LENGTH];
    int num_strings = rand() % MAX_NUM_STRINGS + 1;

    for (int i = 0; i < num_strings; i++) {
        generate_random_string(strings[i], rand() % MAX_STRING_LENGTH + 1);
        printf("Original string %d: %s\n", i, strings[i]);
    }

    for (int i = 0; i < num_strings; i++) {
        reverse_string(strings[i]);
        printf("Reversed string %d: %s\n", i, strings[i]);
    }

    for (int i = 0; i < num_strings; i++) {
        capitalize_string(strings[i]);
        printf("Capitalized string %d: %s\n", i, strings[i]);
    }

    return 0;
}