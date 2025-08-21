//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char str[MAX_LENGTH];
    int i, j, k, l;
    char ch;
    char rev[MAX_LENGTH];
    char upper[MAX_LENGTH];
    char lower[MAX_LENGTH];
    char *token;
    char *delim = ",.?!;:\"'()[]{}<>";

    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);
    strcat(str, "\0");

    // Reverse the string
    for (i = strlen(str) - 1, j = 0; i >= 0; i--, j++) {
        rev[j] = tolower(str[i]);
    }
    printf("\nReversed string: %s\n", rev);

    // Convert to uppercase
    for (i = 0; str[i]!= '\0'; i++) {
        upper[i] = toupper(str[i]);
    }
    printf("Uppercase string: %s\n", upper);

    // Convert to lowercase
    for (i = 0; str[i]!= '\0'; i++) {
        lower[i] = tolower(str[i]);
    }
    printf("Lowercase string: %s\n", lower);

    // Tokenize the string
    token = strtok(str, delim);
    while (token!= NULL) {
        printf("Token: %s\n", token);
        token = strtok(NULL, delim);
    }

    // Count number of words, sentences, and paragraphs
    l = 0;
    for (i = 0; str[i]!= '\0'; i++) {
        if (isspace(str[i])) {
            l++;
        }
    }
    printf("\nNumber of words: %d\n", l + 1);

    k = 0;
    for (i = 0; str[i]!= '\0'; i++) {
        if (str[i] == '.' || str[i] == '!' || str[i] == '?') {
            k++;
        }
    }
    printf("Number of sentences: %d\n", k + 1);

    j = 0;
    for (i = 0; str[i]!= '\0'; i++) {
        if (str[i] == '\n') {
            j++;
        }
    }
    printf("Number of paragraphs: %d\n", j + 1);

    return 0;
}