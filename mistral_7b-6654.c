//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

int is_palindrome(char str[], int start, int end) {
    while (start < end) {
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

void reverse_string(char str[], int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int main() {
    char input[MAX_SIZE];
    int length;
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    length = strlen(input);
    if (length > MAX_SIZE - 1) {
        printf("Error: String too long.\n");
        return 1;
    }
    input[length] = '\0';
    if (is_palindrome(input, 0, length - 1)) {
        printf("%s is a palindrome.\n", input);
    } else {
        reverse_string(input, 0, length - 1);
        if (is_palindrome(input, 0, length - 1)) {
            printf("%s is a palindrome after reversing.\n", input);
        } else {
            printf("%s is not a palindrome.\n", input);
        }
    }
    return 0;
}