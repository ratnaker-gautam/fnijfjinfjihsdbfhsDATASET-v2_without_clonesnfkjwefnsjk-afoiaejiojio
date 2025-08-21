//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    // Initialize random seed
    srand(time(NULL));

    // Define alien language words and their English translations
    char* alien_words[] = {"Zork", "Gorp", "Flibber", "Jibber", "Ploop", "Blibber", "Snarf", "Dork", "Gloop", "Snurp"};
    char* english_words[] = {"Hello", "Goodbye", "Thank you", "Please", "How are you?", "I love you", "What is your name?", "My name is...", "Yes", "No"};

    // Define number of words in each language
    int num_alien_words = sizeof(alien_words)/sizeof(char*);
    int num_english_words = sizeof(english_words)/sizeof(char*);

    // Prompt user for input
    printf("Enter a sentence in English: ");
    fflush(stdin);
    char input[1000];
    fgets(input, 1000, stdin);

    // Convert input to uppercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Split input into words
    char* words[1000];
    int num_words = 0;
    char* token = strtok(input, " ");
    while (token!= NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Translate input into alien language
    for (int i = 0; i < num_words; i++) {
        int rand_index = rand() % num_alien_words;
        printf("%s ", alien_words[rand_index]);
    }
    printf("\n");

    // Translate alien language into English
    for (int i = 0; i < num_words; i++) {
        int rand_index = rand() % num_english_words;
        printf("%s ", english_words[rand_index]);
    }
    printf("\n");

    return 0;
}