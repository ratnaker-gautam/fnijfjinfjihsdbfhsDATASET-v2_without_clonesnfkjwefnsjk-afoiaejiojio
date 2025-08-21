//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024 // Maximum length of a line

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    int i = 0, j = len - 1;
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0; // Not a palindrome
        }
        i++;
        j--;
    }
    return 1; // Palindrome
}

// Function to read a line from standard input
char *read_line() {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    getline(&line, &len, stdin);
    if (line == NULL) {
        fprintf(stderr, "Error: Failed to read line\n");
        exit(1);
    }
    return line;
}

// Function to print a palindrome message
void print_palindrome_message(const char *str) {
    if (is_palindrome(str)) {
        printf("Palindrome\n");
    } else {
        printf("Not a palindrome\n");
    }
}

int main() {
    char *line = NULL;
    while ((line = read_line())!= NULL) {
        print_palindrome_message(line);
        free(line);
    }
    return 0;
}