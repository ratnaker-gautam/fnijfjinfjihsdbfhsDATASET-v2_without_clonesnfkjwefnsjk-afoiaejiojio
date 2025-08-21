//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_STRING_LENGTH (MAX_WORD_LENGTH * 10)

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

int count_words(char *str, int *num_words) {
    int i = 0, count = 0;
    while (str[i] != '\0') {
        if (str[i] == ' ') {
            count++;
        }
        i++;
    }
    count++; // Add one for the last word
    *num_words = count;
    return 0;
}

void reverse_words(char *str) {
    int num_words = 0;
    char *word_start = str;
    char *word_end;

    count_words(str, &num_words);

    for (int i = 0; i < num_words; i++) {
        word_end = strchr(str, ' ');
        reverse_string(word_start);
        str += (word_end - str) + 1; // Move to the next word
        word_start = str;
    }

    reverse_string(str);
}

int main() {
    char input_str[MAX_STRING_LENGTH];

    printf("Enter a string: ");
    fgets(input_str, MAX_STRING_LENGTH, stdin);

    reverse_words(input_str);

    printf("Reversed string: %s\n", input_str);

    return 0;
}