//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_SIZE 256
#define WORD_SIZE 5

void toUpper(char *str) {
    for(int i = 0; str[i] != '\0'; i++) {
        if(isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

int findSubstring(char *haystack, char *needle, int startIndex) {
    int needleLength = strlen(needle);
    int haystackLength = strlen(haystack);

    for(int i = startIndex; i < haystackLength; i++) {
        int j;

        for(j = 0; haystack[i + j] == needle[j]; j++) {
            if(needle[j + 1] == '\0') {
                return i;
            }
        }

        if(haystack[i + j] != needle[j]) {
            break;
        }
    }

    return -1;
}

int main() {
    char inputString[MAX_STRING_SIZE];
    char shock[WORD_SIZE] = {"shock"};
    int index;

    printf("Enter a string: ");
    fgets(inputString, MAX_STRING_SIZE, stdin);
    inputString[strcspn(inputString, "\n")] = '\0';

    while((index = findSubstring(inputString, shock, 0)) != -1) {
        toUpper(inputString + index);
        printf("Found 'shock' at index %d. Converted to uppercase: %s\n", index, inputString + index);
    }

    printf("String after processing: %s\n", inputString);

    return 0;
}