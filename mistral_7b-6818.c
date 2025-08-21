//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 101

void toLower(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length; ++i) {
        str[i] = tolower(str[i]);
    }
}

int isPalindrome(char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    toLower(str);

    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        ++start;
        --end;
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

// The following functions are for testing purposes only

void printArray(char arr[]) {
    printf("[");
    for (int i = 0; i < strlen(arr); ++i) {
        printf("%c, ", arr[i]);
    }
    printf("\b\b]");
}

int main_test() {
    char tests[][MAX_LENGTH] = {
        "racecar",
        "hello",
        "A man a plan a canal Panama",
        "Was it a car or a cat I saw",
        "was it a cat I saw",
        "Able was I ere I saw Elba",
        "Are we not divided?",
        "Evil is evil out of Europe",
        "A Santa at NASA",
        "100101",
        "a"
    };

    for (int i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
        printf("%s: ", tests[i]);
        printArray(tests[i]);
        printf(" -> ");
        if (isPalindrome(tests[i])) {
            printf("Palindrome\n");
        } else {
            printf("Not a palindrome\n");
        }
    }

    return 0;
}