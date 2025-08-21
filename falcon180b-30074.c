//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_SIZE 1000

int isPalindrome(char* str);

int main(int argc, char* argv[]) {
    char line[MAX_LINE_SIZE];
    FILE* fp;
    int count = 0;
    int total = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        total++;
        if (isPalindrome(line)) {
            count++;
        }
    }

    fclose(fp);

    printf("Total lines: %d\n", total);
    printf("Palindrome lines: %d\n", count);

    return 0;
}

int isPalindrome(char* str) {
    int len = strlen(str);
    int i = 0;
    int j = len - 1;

    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
        i++;
        j--;
    }

    return 1;
}