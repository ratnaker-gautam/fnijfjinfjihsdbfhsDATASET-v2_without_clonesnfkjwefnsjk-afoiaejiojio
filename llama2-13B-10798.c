//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 100

void reverse_string(char *str) {
    int i, j, temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char str[MAX_STR_LEN];
    int i, j, k;
    char *ptr;

    // Generate a random string
    srand(time(NULL));
    for (i = 0; i < MAX_STR_LEN; i++) {
        str[i] = 'a' + (rand() % 26);
    }

    // Print the original string
    printf("Original string: %s\n", str);

    // Reverse the string
    reverse_string(str);

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    // Now, let's play a game of word chain!

    // Generate a list of words from the original string
    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) {
            // Find the next word in the string
            for (j = i + 1; j < MAX_STR_LEN; j++) {
                if (str[j] == ' ' || str[j] == '\0') {
                    break;
                }
            }

            // Add the word to the list
            ptr = &str[i];
            while (*ptr != ' ' && *ptr != '\0') {
                ptr++;
            }
            *ptr = '\0';
            printf("Word %d: %s\n", i + 1, ptr);
        }
    }

    // Now, let's play a game of word chain!

    // Print the list of words
    for (i = 0; i < MAX_STR_LEN; i++) {
        if (str[i] != '\0') {
            printf("Word %d: %s\n", i + 1, &str[i]);
        }
    }

    return 0;
}