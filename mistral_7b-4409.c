//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 50
#define WORD_LENGTH 50

// Function to reverse a string
void reverse_string(char *str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to reverse each word in a given quote
void reverse_words(char *quote) {
    char words[MAX_WORDS][WORD_LENGTH];
    int num_words = 0, i = 0, j = 0, word_length;

    while (quote[i] != '\0') {
        if (quote[i] == ' ' || quote[i] == '\'' || quote[i] == '\n') {
            if (num_words > 0) {
                word_length = i - j;
                strncpy(words[num_words], quote + j, word_length);
                words[num_words][word_length] = '\0';
                reverse_string(words[num_words]);
                num_words++;
            }
            if (quote[i] == '\n') {
                break;
            }
            j = i + 1;
        }
        i++;
    }

    printf("\nReversed quote:\n");
    for (int k = 0; k < num_words; k++) {
        printf("%s ", words[k]);
    }
    printf("\n");
}

int main() {
    char cheerful_quote[100] = "Life is short. Smile while you still have teeth.\n"
                              " - Mallory Hopkins\n";

    reverse_words(cheerful_quote);

    return 0;
}