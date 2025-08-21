//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

// Declare the Alien language dictionary
char *alien_dictionary[] = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    " ", ",", ".", "!", "?", ":", ";", "-", "_", "=", "+", "*", "/", "%", "^", "&", "|", "~", "`", "#", "$", "%", "&", "'", "(", ")", "{", "}", "[", "]", "<", ">",
    NULL
};

// Declare the English language dictionary
char *english_dictionary[] = {
    "apple", "banana", "cherry", "dog", "elephant", "fish", "grape", "horse", "ice cream", "juice", "kiwi", "lemon", "mango", "nut", "orange", "peach", "pear", "pineapple", "queen", "rabbit", "strawberry", "tiger", "umbrella", "violin", "watermelon", "x-ray", "yacht", "zebra",
    "Apple", "Banana", "Cherry", "Dog", "Elephant", "Fish", "Grape", "Horse", "Ice Cream", "Juice", "Kiwi", "Lemon", "Mango", "Nut", "Orange", "Peach", "Pear", "Pineapple", "Queen", "Rabbit", "Strawberry", "Tiger", "Umbrella", "Violin", "Watermelon", "X-ray", "Yacht", "Zebra",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    " ", ",", ".", "!", "?", ":", ";", "-", "_", "=", "+", "*", "/", "%", "^", "&", "|", "~", "`", "#", "$", "%", "&", "'", "(", ")", "{", "}", "[", "]", "<", ">",
    NULL
};

// Declare the translation function
char *translate(char *alien_word) {
    // Loop through the Alien language dictionary
    for (int i = 0; alien_dictionary[i] != NULL; i++) {
        // If the Alien word matches an entry in the dictionary, return the corresponding English word
        if (strcmp(alien_word, alien_dictionary[i]) == 0) {
            return english_dictionary[i];
        }
    }

    // If the Alien word is not found in the dictionary, return NULL
    return NULL;
}

// Main function
int main() {
    // Get the Alien text from the user
    char alien_text[MAX_LINE_LENGTH];
    printf("Enter the Alien text: ");
    fgets(alien_text, MAX_LINE_LENGTH, stdin);

    // Split the Alien text into words
    char *alien_words[MAX_LINE_LENGTH];
    int num_words = 0;
    char *word = strtok(alien_text, " ");
    while (word != NULL) {
        alien_words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Translate each Alien word into English
    char *english_text[MAX_LINE_LENGTH];
    for (int i = 0; i < num_words; i++) {
        english_text[i] = translate(alien_words[i]);
    }

    // Join the English words into a sentence
    char english_sentence[MAX_LINE_LENGTH];
    english_sentence[0] = '\0';
    for (int i = 0; i < num_words; i++) {
        strcat(english_sentence, english_text[i]);
        strcat(english_sentence, " ");
    }

    // Print the English translation
    printf("English translation: %s\n", english_sentence);

    return 0;
}