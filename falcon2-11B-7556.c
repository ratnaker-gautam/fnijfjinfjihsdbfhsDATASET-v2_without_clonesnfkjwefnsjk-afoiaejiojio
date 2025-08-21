//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: genius
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
int main() {
    char input[100], corrected[100];
    printf("Enter a sentence: ");
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character from input string
    bool error = false;
    for (int i = 0; input[i]!= '\0'; i++) {
        char lowercase = tolower(input[i]);
        if (isalpha(lowercase) &&!isalpha(tolower(input[i + 1]))) {
            corrected[i] = '\0';
            for (int j = i; j < i + 4; j++) {
                corrected[j] = '\0';
            }
            for (int j = i; j < i + 4; j++) {
                if (isalpha(lowercase) && isalpha(tolower(input[j + 1]))) {
                    corrected[j] = lowercase;
                    i = j + 1;
                    break;
                }
                if (isalpha(lowercase) && isdigit(tolower(input[j + 1]))) {
                    corrected[j] = lowercase;
                    i = j + 1;
                    break;
                }
                if (isalpha(tolower(input[j + 1])) && isdigit(lowercase)) {
                    corrected[j] = lowercase;
                    i = j + 1;
                    break;
                }
                if (isalpha(tolower(input[j + 1])) && isalpha(tolower(input[j + 2])) && isalpha(tolower(input[j + 3])) && isalpha(tolower(input[j + 4]))) {
                    corrected[j] = lowercase;
                    i = j + 1;
                    break;
                }
            }
            if (i == i + 4) {
                error = true;
            }
        }
    }
    if (error) {
        printf("There are spelling errors in the input string.\n");
        printf("Corrected string: %s\n", corrected);
    } else {
        printf("The input string has no spelling errors.\n");
    }
    return 0;
}