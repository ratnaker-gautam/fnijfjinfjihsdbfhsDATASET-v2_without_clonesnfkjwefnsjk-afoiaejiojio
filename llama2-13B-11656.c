//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to generate a random word
char *generate_word(void)
{
    char word[MAX_LENGTH];
    int i, j;

    // Generate a random letter
    for (i = 0; i < MAX_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    // Shuffle the letters
    for (j = 0; j < MAX_LENGTH; j++) {
        int k = rand() % (j + 1);
        char temp = word[j];
        word[j] = word[k];
        word[k] = temp;
    }

    return word;
}

int main(void)
{
    // Create a sentence
    char sentence[MAX_LENGTH * 5];
    int sentence_length = 0;

    // Generate a random word
    char *word = generate_word();

    // Append the word to the sentence
    strcat(sentence, word);
    sentence_length += strlen(word);

    // Generate another random word
    word = generate_word();

    // Append the word to the sentence
    strcat(sentence, word);
    sentence_length += strlen(word);

    // Repeat for a specified number of words
    int num_words = 5;
    for (int i = 0; i < num_words; i++) {
        word = generate_word();
        strcat(sentence, word);
        sentence_length += strlen(word);
    }

    // Print the sentence
    printf("The sentence is: %s\n", sentence);

    // Free the memory allocated for the sentence
    free(sentence);

    return 0;
}