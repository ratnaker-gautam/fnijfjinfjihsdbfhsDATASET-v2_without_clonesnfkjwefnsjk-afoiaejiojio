//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j, temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize each word in a string
void capitalize_words(char *str) {
    int i, j, word_start, word_end;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) {
            word_start = i;
            while (isalpha(str[i]) && str[i] != ' ') {
                word_end = i;
                i++;
            }
            str[word_start] = toupper(str[word_start]);
            for (; word_end < i; word_end++) {
                str[word_end] = str[word_end + 1];
            }
        }
        j++;
    }
}

// Function to replace all occurrences of a word in a string
void replace_word(char *str, char *old_word, char *new_word) {
    int i, j, old_word_len = strlen(old_word);

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (strncmp(str + j, old_word, old_word_len) == 0) {
            j += old_word_len;
            str[j] = new_word[0];
            j++;
        }
    }
}

int main() {
    char str[MAX_LENGTH];
    char old_word[MAX_LENGTH];
    char new_word[MAX_LENGTH];

    // Get the input string from the user
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the string
    reverse_string(str);

    // Capitalize each word in the string
    capitalize_words(str);

    // Replace all occurrences of the word "old" with "new"
    replace_word(str, "old", "new");

    // Print the output string
    printf("Output string: %s\n", str);

    return 0;
}