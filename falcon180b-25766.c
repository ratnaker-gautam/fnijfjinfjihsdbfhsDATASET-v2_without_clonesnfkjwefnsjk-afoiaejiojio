//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000

int is_palindrome(char *line)
{
    int length = strlen(line);
    int i = 0;
    int j = length - 1;

    while (i < j) {
        if (!isalnum(line[i])) {
            i++;
        } else if (!isalnum(line[j])) {
            j--;
        } else {
            if (tolower(line[i])!= tolower(line[j])) {
                return 0;
            }
            i++;
            j--;
        }
    }

    return 1;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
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