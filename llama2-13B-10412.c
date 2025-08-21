//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERN_LENGTH 100
#define MAX_PASSWORD_LENGTH 20

// Function to print a pattern
void print_pattern(char *pattern) {
    int i, j;

    for (i = 0; i < strlen(pattern); i++) {
        for (j = 0; j < strlen(pattern); j++) {
            if (i == j) {
                printf("%c", pattern[i]);
            } else {
                printf("_%c", pattern[i]);
            }
        }
        printf("\n");
    }
}

// Function to print a password
void print_password(char *password) {
    int i, j;

    for (i = 0; i < strlen(password); i++) {
        for (j = 0; j < strlen(password); j++) {
            if (i == j) {
                printf("%c", password[i]);
            } else {
                printf("*%c", password[i]);
            }
        }
        printf("\n");
    }
}

int main() {
    char pattern[MAX_PATTERN_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    // Print a pattern
    print_pattern(pattern);

    // Print a password
    print_password(password);

    return 0;
}