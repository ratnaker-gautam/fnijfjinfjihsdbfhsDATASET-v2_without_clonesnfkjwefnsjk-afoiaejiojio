//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

void reverseString(char *str) {
    int len = strlen(str);
    char temp[MAX_SIZE];
    strcpy(temp, str);
    for (int i = 0; i < len / 2; i++) {
        char c = temp[i];
        temp[i] = temp[len - i - 1];
        temp[len - i - 1] = c;
    }
    strcpy(str, temp);
}

void removeVowels(char *str) {
    char vowels[] = "aeiouAEIOU";
    int len = strlen(str);
    char temp[MAX_SIZE];
    strcpy(temp, str);
    for (int i = 0; i < len; i++) {
        if (strchr(vowels, temp[i]) == NULL) {
            strcat(temp, &temp[i]);
        }
    }
    strcpy(str, temp);
}

void replaceString(char *str, char *oldStr, char *newStr) {
    int len = strlen(str);
    char temp[MAX_SIZE];
    strcpy(temp, str);
    int oldLen = strlen(oldStr);
    int newLen = strlen(newStr);
    for (int i = 0; i <= len - oldLen; i++) {
        if (strncmp(&temp[i], oldStr, oldLen) == 0) {
            strcpy(&temp[i], newStr);
        }
    }
    strcpy(str, temp);
}

int main() {
    char str[] = "Hello World! ";
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);
    removeVowels(str);
    printf("String without vowels: %s\n", str);
    replaceString(str, "World", "Universe");
    printf("String with replaced word: %s\n", str);
    return 0;
}