//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 1024

void brave_string_manipulation(char *str) {
    // 1. Reverse the string
    reverse_string(str);

    // 2. Remove all vowels
    remove_vowels(str);

    // 3. Convert to uppercase
    to_uppercase(str);

    // 4. Remove duplicates
    remove_duplicates(str);

    // 5. Rotate the string by 3 positions
    rotate_string(str, 3);

    // 6. Check if the string is a palindrome
    is_palindrome(str);
}

void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void remove_vowels(char *str) {
    int i, j;

    for (i = 0, j = 0; i < strlen(str); i++) {
        if (str[i] != 'a' && str[i] != 'e' && str[i] != 'i' && str[i] != 'o' && str[i] != 'u') {
            str[j] = str[i];
            j++;
        }
    }

    str[j] = '\0';
}

void to_uppercase(char *str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

void remove_duplicates(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 0; i < strlen(str); i++) {
        if (str[i] != str[j]) {
            str[j] = str[i];
            j++;
        }
    }

    str[j] = '\0';
}

void rotate_string(char *str, int num_positions) {
    int i, j;
    char temp;

    for (i = 0, j = num_positions - 1; i < strlen(str); i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int is_palindrome(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char str[] = "Hello, brave world!";

    brave_string_manipulation(str);

    printf("%s\n", str);

    return 0;
}