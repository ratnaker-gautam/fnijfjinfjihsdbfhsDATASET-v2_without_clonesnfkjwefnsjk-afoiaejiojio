//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_WORDS 100
#define MAX_LETTERS 26

// Function to print a happy message
void print_happy_message() {
    printf("\n*************************************************\n");
    printf("*                                               *\n");
    printf("*          Welcome to Happy Text Processor!       *\n");
    printf("*                                               *\n");
    printf("*************************************************\n");
}

// Function to check if a character is a vowel
int is_vowel(char letter) {
    int vowels[MAX_LETTERS] = { 0 };
    int i;

    vowels[0] = 1; // A
    vowels[1] = 1; // E
    vowels[2] = 1; // I
    vowels[3] = 1; // O
    vowels[4] = 1; // U

    for (i = 0; i < MAX_LETTERS; i++) {
        if (letter == (char) (i + 'A')) {
            return vowels[i];
        }
    }

    return 0;
}

// Function to count the number of vowels in a word
int count_vowels(char *word) {
    int i, count = 0;
    int length = strlen(word);

    for (i = 0; i < length; i++) {
        if (is_vowel(word[i])) {
            count++;
        }
    }

    return count;
}

// Function to process a line of text and print the number of happy words
void process_line(char *line) {
    char *token, *words[MAX_WORDS];
    int i, num_happy_words = 0;
    int num_words = 0;

    // Split the line into words using strtok
    token = strtok(line, " ");

    while (token != NULL) {
        words[num_words] = token;
        num_words++;

        token = strtok(NULL, " ");
    }

    // Process each word and count the number of happy words
    for (i = 0; i < num_words; i++) {
        int num_vowels = count_vowels(words[i]);

        if (num_vowels >= 3 && num_vowels <= 5) {
            num_happy_words++;
            printf("%s is a happy word! It has %d vowels.\n", words[i], num_vowels);
        }
    }

    printf("Number of happy words in this line: %d\n", num_happy_words);
}

int main() {
    print_happy_message();

    char buffer[MAX_BUFFER_SIZE];

    while (fgets(buffer, MAX_BUFFER_SIZE, stdin) != NULL) {
        process_line(buffer);
    }

    return 0;
}