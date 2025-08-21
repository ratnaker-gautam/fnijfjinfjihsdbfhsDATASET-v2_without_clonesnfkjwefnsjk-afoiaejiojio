//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse(char *str, int start, int end) {
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int isPalindrome(char *str) {
    int length = strlen(str);
    if (length <= 1) {
        return 1;
    }

    for (int i = 0; i < length / 2; i++) {
        if (tolower(str[i]) != tolower(str[length - i - 1])) {
            return 0;
        }
    }

    reverse(str, 0, length - 1);

    if (strlen(str) > length) {
        return 0;
    }

    for (int i = 0; i < length / 2; i++) {
        if (tolower(str[i]) != tolower(str[length - i - 1])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    printf("In the ruins of civilization,\n");
    printf("Amidst the ashes of forgotten lore,\n");
    printf("Enter a string to check its palindrome:\n");

    fgets(input, sizeof(input), stdin);

    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    if (isPalindrome(input)) {
        printf("The string you entered,\n");
        printf("A mirrored reflection of itself,\n");
        printf("Is indeed a palindrome.\n");
    } else {
        printf("The string you entered,\n");
        printf("A fleeting echo in the desert of time,\n");
        printf("Is not a palindrome.\n");
    }

    return 0;
}