//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find and replace all occurrences of a word in a string
void replace_word(char *str, char *old_word, char *new_word) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] == old_word[0]) {
            j = 1;
            while (str[i + j] != '\0' && str[i + j] == old_word[j]) {
                j++;
            }
            if (j > 0) {
                str[i + j] = new_word[0];
            }
        }
    }
}

int main() {
    char str[MAX_LENGTH];
    char old_word[] = "old";
    char new_word[] = "new";

    // Read input string from user
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the string
    reverse_string(str);

    // Find and replace all occurrences of "old" with "new"
    replace_word(str, old_word, new_word);

    // Print the modified string
    printf("Modified string: %s\n", str);

    return 0;
}