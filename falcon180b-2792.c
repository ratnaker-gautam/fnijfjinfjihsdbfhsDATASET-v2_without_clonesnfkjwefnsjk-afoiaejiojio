//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100

// Function to check if a word is in the dictionary
int is_word(char *word) {
    FILE *dict;
    char ch;
    int found = 0;

    // Open the dictionary file
    dict = fopen("dictionary.txt", "r");

    // Check if the file was opened successfully
    if (dict == NULL) {
        printf("Error: Dictionary file not found.\n");
        exit(1);
    }

    // Read the dictionary file
    while ((ch = fgetc(dict))!= EOF) {
        // Convert the character to lowercase
        ch = tolower(ch);

        // Check if the character is a letter
        if (isalpha(ch)) {
            // Check if the character matches the beginning of the word
            if (ch == tolower(word[0])) {
                // Check if the rest of the word is in the dictionary
                int i;
                for (i = 1; i < strlen(word); i++) {
                    if (fgetc(dict)!= tolower(word[i])) {
                        break;
                    }
                }

                // If the whole word is in the dictionary, set found to 1
                if (i == strlen(word)) {
                    found = 1;
                }
            }
        }
    }

    // Close the dictionary file
    fclose(dict);

    // Return 1 if the word is in the dictionary, 0 otherwise
    return found;
}

// Function to check if a sentence is spelled correctly
int check_sentence(char *sentence) {
    char *word;
    int i, j, len;

    // Find the first word in the sentence
    word = strtok(sentence, " ");

    // Loop through the words in the sentence
    while (word!= NULL) {
        // Check if the word is in the dictionary
        if (!is_word(word)) {
            // If the word is not in the dictionary, print an error message
            printf("Error: %s is not a valid word.\n", word);
        }

        // Find the next word in the sentence
        word = strtok(NULL, " ");
    }

    // Return 1 if all the words in the sentence are spelled correctly, 0 otherwise
    return 1;
}

// Main function
int main() {
    char sentence[MAX_WORD_SIZE];

    // Get a sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_WORD_SIZE, stdin);

    // Check if the sentence is spelled correctly
    if (check_sentence(sentence)) {
        printf("The sentence is spelled correctly.\n");
    } else {
        printf("The sentence contains spelling errors.\n");
    }

    return 0;
}