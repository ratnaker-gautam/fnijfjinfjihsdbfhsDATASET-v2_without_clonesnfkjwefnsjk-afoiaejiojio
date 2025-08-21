//Falcon2-11B DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void appendToString(char* str, char c) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        if (str[i] == '\0') {
            str[i] = c;
            return;
        }
    }
    str[i] = c;
}

void reverseString(char* str) {
    int i, j, k;
    char temp;

    for (i = 0, j = strlen(str) - 1, k = 0; i < j; i++, j--, k++) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void printString(char* str) {
    printf("%s", str);
}

int main() {
    char str1[MAX_LENGTH] = "Hello";
    char str2[MAX_LENGTH] = "World";
    char str3[MAX_LENGTH];

    appendToString(str1, '!');
    printString(str1);
    appendToString(str2, '?');
    printString(str2);

    reverseString(str1);
    printString(str1);

    reverseString(str2);
    printString(str2);

    strcpy(str3, str1);
    printString(str3);

    strcpy(str3, str2);
    printString(str3);

    return 0;
}