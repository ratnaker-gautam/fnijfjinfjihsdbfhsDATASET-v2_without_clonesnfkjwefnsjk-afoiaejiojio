//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 10

// Structure to hold the dictionary
typedef struct {
    char *english;
    char *alien;
} Dictionary;

// Function prototypes
void initializeDictionary(Dictionary *dict);
void translateSentence(char *input, Dictionary *dict, char *output);
void toLowercase(char *str);

int main() {
    Dictionary dict[DICTIONARY_SIZE];
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 4]; // Output size can be more due to encoding

    // Initialize the dictionary
    initializeDictionary(dict);

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop if the user types 'exit'
        }

        translateSentence(input, dict, output);
        printf("Alien Translation: %s\n", output);
    }

    printf("Goodbye!\n");
    return 0;
}

void initializeDictionary(Dictionary *dict) {
    dict[0].english = "hello";  dict[0].alien = "zort";
    dict[1].english = "world";  dict[1].alien = "glog";
    dict[2].english = "friend"; dict[2].alien = "blor";
    dict[3].english = "goodbye";dict[3].alien = "frin";
    dict[4].english = "please"; dict[4].alien = "sklap";
    dict[5].english = "thank";  dict[5].alien = "grub";
    dict[6].english = "yes";    dict[6].alien = "zok";
    dict[7].english = "no";     dict[7].alien = "nark";
    dict[8].english = "help";   dict[8].alien = "quish";
    dict[9].english = "love";   dict[9].alien = "flek";
}

void translateSentence(char *input, Dictionary *dict, char *output) {
    char *word;
    char temp_output[MAX_LENGTH] = "";
    char delimiter[] = " ";
    int first = 1;

    toLowercase(input); // Convert to lowercase for matching

    // Tokenize the input to get each word
    word = strtok(input, delimiter);
    while (word != NULL) {
        int found = 0;
        // Search for the word in the dictionary
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(word, dict[i].english) == 0) {
                if (!first) {
                    strcat(temp_output, " "); // Add space for multiple words
                }
                strcat(temp_output, dict[i].alien);
                found = 1;
                first = 0; // After the first word, we won't need to manipulate spacing
                break;
            }
        }
        if (!found) {
            // If not found, just return the original word
            if (!first) {
                strcat(temp_output, " "); // Add space for multiple words if necessary
            }
            strcat(temp_output, word);
        }
        word = strtok(NULL, delimiter); // Get next word
    }

    strcpy(output, temp_output); // Copy the final translation to output
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}