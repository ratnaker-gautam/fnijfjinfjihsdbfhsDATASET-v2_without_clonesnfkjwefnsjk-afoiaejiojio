//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 10000

int is_palindrome(char *line);

int main(void) {
    char line[MAX_LINE_LENGTH];

    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    if (is_palindrome(line)) {
        printf("The line is a palindrome.\n");
    } else {
        printf("The line is not a palindrome.\n");
    }

    return 0;
}

int is_palindrome(char *line) {
    int length = strlen(line);
    char *start = line;
    char *end = line + length - 1;

    // Remove non-alphanumeric characters and convert to lowercase
    while (start < end) {
        *start = tolower(*start);
        if (!isalnum(*start)) {
            start++;
        } else {
            start++;
            end--;
        }
    }

    // Compare the start and end of the line
    while (start < end) {
        if (*start!= *end) {
            return 0;
        }
        start++;
        end--;
    }

    return 1;
}