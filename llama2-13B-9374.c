//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_TEXT_LENGTH 100

// Define a function to generate a random word
void generate_random_word(char *word) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }
}

// Define a function to shuffle the words in the text
void shuffle_words(char *text) {
    int i, j, temp;
    for (i = 0; i < strlen(text); i++) {
        for (j = i + 1; j < strlen(text); j++) {
            temp = text[i];
            text[i] = text[j];
            text[j] = temp;
        }
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;

    // Generate a random word
    generate_random_word(word);

    // Print the random word
    printf("The word is: %s\n", word);

    // Read in the text from the user
    printf("Enter a sentence or phrase: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Shuffle the words in the text
    shuffle_words(text);

    // Count the number of words in the text
    word_count = count_words(text);

    // Print the number of words and the shuffled text
    printf("There are %d words in the text.\n", word_count);
    printf("The shuffled text is: %s\n", text);

    return 0;
}

// Define a function to count the number of words in a string
int count_words(char *text) {
    int word_count = 0;
    int i;
    for (i = 0; i < strlen(text); i++) {
        if (text[i] == ' ' || text[i] == '\n') {
            word_count++;
        }
    }
    return word_count;
}