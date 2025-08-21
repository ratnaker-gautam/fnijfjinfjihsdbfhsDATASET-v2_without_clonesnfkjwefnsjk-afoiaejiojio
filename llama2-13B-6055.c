//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

// Generate a random string of length 10-1024
void generate_random_string(char *str) {
    int len = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[len] = '\0';
}

// Check if the given string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Generate a random palindrome of length 10-1024
void generate_random_palindrome(char *str) {
    int len = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[len] = '\0';
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            str[i] = str[len - i - 1];
        }
    }
}

int main() {
    char str[MAX_LENGTH];
    generate_random_string(str);
    printf("Original string: %s\n", str);

    // Check if the original string is a palindrome
    if (is_palindrome(str)) {
        printf("Original string is a palindrome!\n");
    } else {
        printf("Original string is not a palindrome.\n");
    }

    // Generate a random palindrome of the same length as the original string
    generate_random_palindrome(str);
    printf("Palindrome: %s\n", str);

    return 0;
}