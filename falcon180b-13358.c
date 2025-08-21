//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i, j;
    for(i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if(tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string contains only alphabets
int isAlphabet(char* str) {
    int i;
    for(i = 0; str[i]!= '\0'; i++) {
        if(!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to scan a file for viruses
void scanFile(FILE* fp, char* virusName) {
    char line[1024];
    while(fgets(line, sizeof(line), fp)!= NULL) {
        if(isAlphabet(line)) {
            if(isPalindrome(line)) {
                printf("Possible virus found: %s\n", line);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    if(argc < 3) {
        printf("Usage: %s <filename> <virusname>\n", argv[0]);
        return 1;
    }
    FILE* fp = fopen(argv[1], "r");
    if(fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    scanFile(fp, argv[2]);
    fclose(fp);
    return 0;
}