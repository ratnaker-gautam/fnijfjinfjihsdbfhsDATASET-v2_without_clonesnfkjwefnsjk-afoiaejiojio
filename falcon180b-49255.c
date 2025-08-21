//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: interoperable
#include <stdio.h>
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

void toUpper(char *str) {
    int i;

    for (i = 0; str[i]!= '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

void toLower(char *str) {
    int i;

    for (i = 0; str[i]!= '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    char *ptr;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    ptr = strtok(input, " ");
    while (ptr!= NULL) {
        strcat(output, ptr);
        strcat(output, " ");
        ptr = strtok(NULL, " ");
    }

    printf("Original string: %s\n", input);
    printf("Modified string: %s\n", output);

    reverse(output);
    printf("Reversed string: %s\n", output);

    toUpper(output);
    printf("Uppercase string: %s\n", output);

    toLower(output);
    printf("Lowercase string: %s\n", output);

    return 0;
}