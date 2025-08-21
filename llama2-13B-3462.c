//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

void print_banner(void);
int generate_random_string(char *str, int len);
int check_if_palindrome(char *str);

int main(void) {
    print_banner();

    char str[MAX_LENGTH];
    int len = generate_random_string(str, MAX_LENGTH);
    if (len == 0) {
        printf("Error: Could not generate random string\n");
        return 1;
    }

    if (check_if_palindrome(str) == 0) {
        printf("Palindrome found: %s\n", str);
    } else {
        printf("Not a palindrome: %s\n", str);
    }

    return 0;
}

void print_banner(void) {
    printf("Satisfied Coding Challenge\n");
    printf("=================================\n");
    printf("Welcome to the land of coding delights, where the syntax is sweet and the semicolons are plenty.\n");
    printf("In this realm, the compiler is always satisfied, and the code runs like a dream.\n");
    printf("So sit back, relax, and let the code flow like a river of pure delight.\n");
    printf("And remember, the magic number is always 42... or is it?\n");
}

int generate_random_string(char *str, int len) {
    int i, j;
    for (i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    return len;
}

int check_if_palindrome(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < strlen(str); i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }
    return 1;
}