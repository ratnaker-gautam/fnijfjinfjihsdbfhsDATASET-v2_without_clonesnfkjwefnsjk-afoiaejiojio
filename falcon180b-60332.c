//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: future-proof
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000

int is_palindrome(char *line);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (is_palindrome(line)) {
            printf("%s\n", line);
        }
    }

    fclose(file);
    return 0;
}

int is_palindrome(char *line) {
    int length = strlen(line);
    if (length < 2) {
        return 0;
    }

    int start = 0;
    int end = length - 1;

    while (start < end) {
        while (start < end &&!isalnum(line[start])) {
            start++;
        }
        while (start < end &&!isalnum(line[end])) {
            end--;
        }
        if (tolower(line[start])!= tolower(line[end])) {
            return 0;
        }
        start++;
        end--;
    }

    return 1;
}