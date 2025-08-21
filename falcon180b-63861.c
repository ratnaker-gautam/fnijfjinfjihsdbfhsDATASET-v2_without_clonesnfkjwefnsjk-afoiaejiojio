//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int i, j;
    int length;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    // Remove leading/trailing whitespace
    for (i = 0; i < length; i++) {
        if (isspace(input[i])) {
            if (i == 0) {
                continue;
            }
            break;
        }
        if (i == length - 1) {
            input[i] = '\0';
        }
    }

    // Reverse the string
    for (i = 0, j = strlen(input) - 1; i < j; i++, j--) {
        char temp = input[i];
        input[i] = input[j];
        input[j] = temp;
    }

    // Remove leading/trailing whitespace
    for (i = 0; i < length; i++) {
        if (isspace(input[i])) {
            if (i == 0) {
                continue;
            }
            break;
        }
        if (i == length - 1) {
            input[i] = '\0';
        }
    }

    strcpy(output, input);
    printf("Reversed string: %s\n", output);

    return 0;
}