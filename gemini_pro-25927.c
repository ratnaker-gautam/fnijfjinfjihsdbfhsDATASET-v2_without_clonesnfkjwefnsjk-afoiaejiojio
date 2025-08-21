//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum word length
#define MAX_WORD_LENGTH 20

// Create a dictionary of commonly misspelled words and their correct spellings
char *dictionary[] = {
    "accomodate", "accommodate",
    "adress", "address",
    "beleive", "believe",
    "buisness", "business",
    "definately", "definitely",
    "enviroment", "environment",
    "existance", "existence",
    "freind", "friend",
    "goverment", "government",
    "harrass", "harass",
    "independant", "independent",
    "inteligence", "intelligence",
    "judgement", "judgment",
    "knowlege", "knowledge",
    "liason", "liaison",
    "maintanance", "maintenance",
    "millenium", "millennium",
    "neccessary", "necessary",
    "occassion", "occasion",
    "percieve", "perceive",
    "personalty", "personality",
    "phsychology", "psychology",
    "recieve", "receive",
    "religeon", "religion",
    "seperate", "separate",
    "soceity", "society",
    "supercede", "supersede",
    "threshhold", "threshold",
    "untill", "until",
    "vaccuum", "vacuum",
    "wierd", "weird"
};

// Function to check if a word is misspelled
int is_misspelled(char *word) {
    // Convert the word to lowercase for comparison
    for (int i = 0; word[i] != '\0'; i++) {
        word[i] = tolower(word[i]);
    }

    // Loop through the dictionary and check if the word is present
    for (int i = 0; i < sizeof(dictionary) / sizeof(char *); i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 0; // Word is correctly spelled
        }
    }

    // Word is not in the dictionary, so it is misspelled
    return 1;
}

// Function to correct a misspelled word
char *correct_word(char *word) {
    // Convert the word to lowercase for comparison
    for (int i = 0; word[i] != '\0'; i++) {
        word[i] = tolower(word[i]);
    }

    // Loop through the dictionary and find the correct spelling of the word
    for (int i = 0; i < sizeof(dictionary) / sizeof(char *); i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return dictionary[i + 1]; // Return the correct spelling
        }
    }

    // Word is not in the dictionary, so we cannot correct it
    return NULL;
}

// Main function
int main() {
    // Get the input text from the user
    char text[1000];
    printf("Enter the text to be checked for spelling errors: ");
    fgets(text, sizeof(text), stdin);

    // Tokenize the text into words
    char *words[100];
    int num_words = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Check each word for spelling errors and correct them if necessary
    for (int i = 0; i < num_words; i++) {
        if (is_misspelled(words[i])) {
            char *correct_spelling = correct_word(words[i]);
            if (correct_spelling != NULL) {
                printf("The word '%s' is misspelled. The correct spelling is '%s'.\n", words[i], correct_spelling);
                words[i] = correct_spelling;
            }
        }
    }

    // Print the corrected text
    printf("The corrected text is:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}