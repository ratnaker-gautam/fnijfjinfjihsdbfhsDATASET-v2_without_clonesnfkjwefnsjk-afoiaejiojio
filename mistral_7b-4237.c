//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

// Function to check if a string is palindrome
int is_palindrome(char str[], int start, int end) {
    while (start < end) {
        // If string is not palindrome then return false
        if (str[start] != str[end]) {
            return 0;
        }
        // Move start towards beginning and end towards end
        start++;
        end--;
    }
    // If we reach here then all characters are equal
    return 1;
}

// Function to remove spaces and convert string to lowercase
void process_string(char str[]) {
    int len = strlen(str), i;
    for (i = 0; i < len; i++) {
        if (isspace(str[i])) {
            for (; i < len - 1 && isspace(str[i + 1]); i++) {
                memmove(str + i, str + i + 1, sizeof(char) * (len - i - 1));
            }
            len--;
        } else {
            str[i] = tolower(str[i]);
        }
    }
    str[len] = '\0';
}

// Function to check if a given word is palindrome
void check_palindrome(char word[]) {
    if (strlen(word) <= 1) {
        printf("%s is a palindrome.\n", word);
        return;
    }
    process_string(word);
    if (is_palindrome(word, 0, strlen(word) - 1)) {
        printf("%s is a palindrome.\n", word);
    } else {
        printf("%s is not a palindrome.\n", word);
    }
}

int main() {
    char str[MAX_SIZE], *token;
    int count = 0;
    printf("Enter a string separated by spaces: ");
    fgets(str, MAX_SIZE, stdin);
    token = strtok(str, " ");
    while (token != NULL) {
        check_palindrome(token);
        token = strtok(NULL, " ");
        count++;
    }
    printf("Total words checked: %d\n", count);
    return 0;
}