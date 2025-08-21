//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERN_LENGTH 100
#define MAX_PASSWORDS 5

// Function to print a pattern
void print_pattern(char *pattern) {
    int i, j;
    for (i = 0; i < strlen(pattern); i++) {
        for (j = 0; j < strlen(pattern); j++) {
            if (i == j) {
                printf(" %c", pattern[i]);
            } else {
                printf(" %c%c", pattern[i], pattern[j]);
            }
        }
        printf("\n");
    }
}

// Function to check if a password is correct
int check_password(char *password, char *correct_password) {
    int i, j;
    for (i = 0; i < strlen(password); i++) {
        for (j = 0; j < strlen(correct_password); j++) {
            if (password[i] != correct_password[j]) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    char *patterns[] = {"@#$%^&*()", "'£$%^&*()", "#,./;:[]", "ABCDEFGHIJKLMNOPQRSTUVWXYZ"};
    char *passwords[] = {"password1", "password2", "password3", "password4", "password5"};
    int correct = 0;
    int i, j;

    for (i = 0; i < sizeof(patterns) / sizeof(patterns[0]); i++) {
        print_pattern(patterns[i]);
        for (j = 0; j < sizeof(passwords) / sizeof(passwords[0]); j++) {
            if (check_password(passwords[j], patterns[i])) {
                correct++;
            }
        }
    }
    printf("Correct passwords found: %d\n", correct);
    return 0;
}