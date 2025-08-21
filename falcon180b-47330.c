//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int i, j, length;
    char *p;

    printf("Welcome to the String Manipulation Program!\n");
    printf("Please enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove leading and trailing whitespace
    p = input;
    while (*p && isspace(*p)) {
        p++;
    }
    length = strlen(p);
    while (length > 0 && isspace(p[length - 1])) {
        length--;
    }
    strncpy(output, p, length);
    output[length] = '\0';

    // Reverse the string
    for (i = 0, j = length - 1; i < j; i++, j--) {
        char temp = output[i];
        output[i] = output[j];
        output[j] = temp;
    }

    // Capitalize the first letter of each word
    p = output;
    while (*p) {
        if (isspace(*p)) {
            *p = toupper(*(p + 1));
        }
        p++;
    }

    // Replace all vowels with "a"
    for (i = 0; i < length; i++) {
        if (tolower(output[i]) == 'a' || tolower(output[i]) == 'e' || tolower(output[i]) == 'i' || tolower(output[i]) == 'o' || tolower(output[i]) == 'u') {
            output[i] = 'a';
        }
    }

    // Output the manipulated string
    printf("The manipulated string is:\n%s\n", output);

    return 0;
}