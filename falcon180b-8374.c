//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

int main() {
    char string1[MAX_LENGTH];
    char string2[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Enter first string: ");
    fgets(string1, MAX_LENGTH, stdin);
    printf("Enter second string: ");
    fgets(string2, MAX_LENGTH, stdin);

    // Remove whitespace from the beginning and end of each string
    int length1 = strlen(string1);
    int length2 = strlen(string2);

    char *ptr1 = string1;
    char *ptr2 = string2;

    while (isspace(*ptr1)) {
        ptr1++;
    }
    while (isspace(*ptr2)) {
        ptr2++;
    }

    length1 = strlen(ptr1);
    length2 = strlen(ptr2);

    // Concatenate the two strings
    strcat(output, ptr1);
    strcat(output, " ");
    strcat(output, ptr2);

    // Reverse the order of the words in the resulting string
    char *word = strtok(output, " ");
    char *prev_word = NULL;

    while (word!= NULL) {
        if (prev_word!= NULL) {
            strcat(output, " ");
        }
        strcat(output, word);
        prev_word = word;
        word = strtok(NULL, " ");
    }

    // Convert the resulting string to uppercase
    char *ptr = output;
    while (*ptr!= '\0') {
        *ptr = toupper(*ptr);
        ptr++;
    }

    printf("Result: %s\n", output);

    return 0;
}