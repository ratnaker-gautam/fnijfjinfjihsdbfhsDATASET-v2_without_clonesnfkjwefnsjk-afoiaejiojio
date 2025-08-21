//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to search for a given character in a given string
int searchCharacter(char* str, int length, char ch) {
    for (int i = 0; i < length; i++) {
        if (str[i] == ch) {
            return i;
        }
    }
    return -1; // Character not found
}

// Function to search for a given substring in a given string
int searchSubstring(char* str, int length, char* substring) {
    int subLength = strlen(substring);
    int index = 0;
    for (int i = 0; i < length; i++) {
        if (strcmp(substring, str + i) == 0) {
            return index + subLength;
        }
        index = searchCharacter(str + i, length - i, substring[0]);
        if (index!= -1) {
            index++;
        }
        if (index == -1) {
            index = 0;
        }
    }
    return -1; // Substring not found
}

int main() {
    char str[100];
    char substring[100];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove trailing newline

    printf("Enter a substring to search: ");
    fgets(substring, sizeof(substring), stdin);
    substring[strcspn(substring, "\n")] = '\0'; // Remove trailing newline

    int index = searchSubstring(str, strlen(str), substring);
    if (index!= -1) {
        printf("Substring found at index %d\n", index);
    } else {
        printf("Substring not found\n");
    }

    return 0;
}