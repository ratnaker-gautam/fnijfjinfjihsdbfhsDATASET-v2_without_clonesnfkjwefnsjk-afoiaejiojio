//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

int main() {
    char str[MAX_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_LEN, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character

    printf("Original string: %s\n", str);

    // Reverse the string
    char rev[MAX_LEN];
    int len = strlen(str);
    for (int i = len - 1; i >= 0; i--) {
        rev[i] = str[len - 1 - i];
    }
    rev[len] = '\0';

    printf("Reversed string: %s\n", rev);

    // Remove all whitespace characters
    char no_whitespace[MAX_LEN];
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (!isspace(str[i])) {
            no_whitespace[j++] = str[i];
        }
    }
    no_whitespace[j] = '\0';

    printf("String without whitespace: %s\n", no_whitespace);

    // Convert all characters to uppercase
    char upper[MAX_LEN];
    for (int i = 0; i < len; i++) {
        upper[i] = toupper(str[i]);
    }
    upper[len] = '\0';

    printf("String in uppercase: %s\n", upper);

    // Convert all characters to lowercase
    char lower[MAX_LEN];
    for (int i = 0; i < len; i++) {
        lower[i] = tolower(str[i]);
    }
    lower[len] = '\0';

    printf("String in lowercase: %s\n", lower);

    return 0;
}