//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int length = strlen(str);
    int i, j;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }

    return 1;
}

// Function to scan a file for viruses
void scanFile(FILE *file) {
    char line[1024];
    int lineNumber = 1;
    int virusFound = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (isPalindrome(line)) {
            printf("Line %d: Possible virus detected!\n", lineNumber);
            virusFound = 1;
        }
        lineNumber++;
    }

    if (!virusFound) {
        printf("No viruses found.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    scanFile(file);

    fclose(file);
    return 0;
}