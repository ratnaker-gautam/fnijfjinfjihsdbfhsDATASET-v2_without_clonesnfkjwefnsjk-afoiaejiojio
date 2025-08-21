//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 50

void happy_string_manipulation(char *str) {
    int len = strlen(str);

    // Add some happy vibes to the string!
    for (int i = 0; i < len; i++) {
        if (str[i] == 'a') {
            str[i] = 'A';
        } else if (str[i] == 'e') {
            str[i] = 'E';
        } else if (str[i] == 'i') {
            str[i] = 'I';
        } else if (str[i] == 'o') {
            str[i] = 'O';
        } else if (str[i] == 'u') {
            str[i] = 'U';
        } else if (str[i] == 'y') {
            str[i] = 'Y';
        }
    }

    // Make the string longer and more fun!
    for (int i = len; i < MAX_STR_LEN; i++) {
        str[i] = 'H';
    }

    // Add some random happiness to the string!
    for (int i = 0; i < len; i++) {
        int random = rand() % 2;
        if (random == 0) {
            str[i] = '!' + str[i];
        } else {
            str[i] = str[i] + '!';
        }
    }

    // Print the happy string!
    printf("Happy string: %s\n", str);
}

int main() {
    char str[MAX_STR_LEN];

    // Ask the user for a string!
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Manipulate the string with happy vibes!
    happy_string_manipulation(str);

    return 0;
}