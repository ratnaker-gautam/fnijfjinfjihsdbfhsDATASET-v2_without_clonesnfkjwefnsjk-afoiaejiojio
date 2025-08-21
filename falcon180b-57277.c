//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void capitalize(char *str) {
    int i;

    for (i = 0; str[i]!= '\0'; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

void remove_whitespace(char *str) {
    int i, j;

    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

int main() {
    char input_string[MAX_LENGTH];
    char *token;
    int count = 0;

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    token = strtok(input_string, " ");
    while (token!= NULL) {
        count++;
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }

    printf("Total number of words: %d\n", count);

    return 0;
}