//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define ASCII_VALUE_A 65
#define ASCII_VALUE_Z 90
#define ASCII_VALUE_a 97
#define ASCII_VALUE_z 122

int isValidInput(char input[]) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        if (!isalpha(input[i])) {
            return 0;
        }
    }
    return 1;
}

int getInput(char input[]) {
    printf("Enter a string (max %d characters):\n", MAX_LENGTH);
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    return strlen(input);
}

int calculateChecksum(char input[]) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(input); i++) {
        sum += tolower(input[i]) - ASCII_VALUE_A + 1;
    }
    return sum % 101;
}

int main() {
    char input[MAX_LENGTH];
    int length;
    int checksum;

    length = getInput(input);

    if (isValidInput(input) && length > 0) {
        checksum = calculateChecksum(input);
        printf("The checksum of \"%s\" is %d.\n", input, checksum);
    } else {
        printf("Invalid input.\n");
    }

    return 0;
}