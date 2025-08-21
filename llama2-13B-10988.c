//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARRAY_SIZE 100

// Function to generate a random word
char *get_random_word(void)
{
    static const char *word_list[] = {"cat", "dog", "elephant", "banana", "car"};
    int i = rand() % sizeof(word_list) / sizeof(word_list[0]);
    return word_list[i];
}

// Function to generate a random sentence
char *get_random_sentence(void)
{
    char *words[MAX_ARRAY_SIZE];
    int i = 0;

    // Generate random words and store in an array
    while (i < MAX_ARRAY_SIZE && i < MAX_LINE_LENGTH) {
        words[i] = get_random_word();
        i++;
    }

    // Generate a sentence by concatenating the words
    char *sentence = malloc(i * sizeof(char));
    for (int j = 0; j < i; j++) {
        sentence[j] = words[j];
    }

    return sentence;
}

int main(void)
{
    // Generate a random sentence and print it
    char *sentence = get_random_sentence();
    printf("%s\n", sentence);

    // Generate a random word and print it
    char *word = get_random_word();
    printf("%s\n", word);

    // Get user input and print it
    char user_input[MAX_LINE_LENGTH];
    printf("Enter a sentence: ");
    fgets(user_input, MAX_LINE_LENGTH, stdin);
    printf("You entered: %s\n", user_input);

    // Generate a random sentence and compare it with the user input
    sentence = get_random_sentence();
    if (strcmp(sentence, user_input) == 0) {
        printf("You and the computer have the same sentence!\n");
    } else {
        printf("Your sentence is different from the computer's sentence.\n");
    }

    return 0;
}