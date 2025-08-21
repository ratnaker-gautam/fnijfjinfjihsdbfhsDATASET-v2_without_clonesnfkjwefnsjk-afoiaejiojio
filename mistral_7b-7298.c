//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50

// Function to print the length of a given string
int printStringLength(char *str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    printf("Length of string '%s' is %d.\n", str, len);
    return len;
}

// Function to compare two names and determine if they belong to the same family
bool areNamesFromTheSameFamily(char *name1, char *name2) {
    bool isFromSameFamily = false;
    int len1 = printStringLength(name1);
    int len2 = printStringLength(name2);

    // Comparing the last character of both names to determine the family
    if (len1 > len2) {
        len1--;
    }
    if (len2 > len1) {
        len2--;
    }

    if ((strcmp(name1 + (len1 - 2), "Capulet") == 0) && (strcmp(name2 + (len2 - 2), "Capulet") == 0)) {
        isFromSameFamily = true;
    } else if ((strcmp(name1 + (len1 - 2), "Montague") == 0) && (strcmp(name2 + (len2 - 2), "Montague") == 0)) {
        isFromSameFamily = true;
    }

    return isFromSameFamily;
}

int main() {
    // Declaring an array of strings to store the names of various characters
    char names[10][MAX_NAME_LENGTH] = {
        "RomeoMontague",
        "MercutioMontague",
        "BenvolioMontague",
        "TybaltCapulet",
        "MarthaCapulet",
        "JulietCapulet",
        "FriarLawrence",
        "Nurse",
        "Balthasar",
        "Capulet"
    };

    int i, j;

    // Looping through the array and comparing each pair of names
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            printf("Comparing names '%s' and '%s'\n", names[i], names[j]);
            if (areNamesFromTheSameFamily(names[i], names[j])) {
                printf("They belong to the same family!\n");
            } else {
                printf("They belong to different families.\n");
            }
        }
    }

    return 0;
}