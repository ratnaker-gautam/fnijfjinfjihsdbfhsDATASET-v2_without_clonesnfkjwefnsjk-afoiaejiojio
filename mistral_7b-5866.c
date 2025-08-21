//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define NUM_WORDS 100

// Function to reverse a string in place
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to split a line into words and store them in an array
void split_line(char line[], char words[][NUM_WORDS], int *num_words) {
    int i = 0, j = 0;
    char *token = strtok(&line[0], " \t\n");
    while (token != NULL) {
        strcpy(words[i++], token);
        if (i == NUM_WORDS) {
            fprintf(stderr, "Too many words in line!\n");
            exit(EXIT_FAILURE);
        }
        token = strtok(NULL, " \t\n");
    }
    *num_words = i;
}

int main(void) {
    char input_line[MAX_LINE_LENGTH], words[NUM_WORDS][NUM_WORDS];
    int num_words;

    printf("Enter some text, type 'q' to quit:\n");

    while (fgets(input_line, MAX_LINE_LENGTH, stdin) != NULL) {
        split_line(input_line, words, &num_words);

        printf("You entered: ");
        for (int i = 0; i < num_words; i++) {
            printf("%s", words[i]);
            if (i < num_words - 1)
                printf(" %s", words[i + 1] ? "and " : "");
        }
        putchar('\n');

        printf("Reversed: ");
        for (int i = num_words - 1; i >= 0; i--) {
            reverse_string(words[i]);
            printf("%s", words[i]);
            if (i > 0)
                printf(" %s", words[i - 1] ? "and " : "");
        }
        putchar('\n');
    }

    return EXIT_SUCCESS;
}