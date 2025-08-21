//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 50
#define DICTIONARY_SIZE 10

typedef struct {
    char *english;
    char *catLanguage;
} Translation;

Translation dictionary[DICTIONARY_SIZE] = {
    {"hello", "meow"},
    {"cat", "purr"},
    {"food", "munch"},
    {"play", "chase"},
    {"sleep", "nap"},
    {"friend", "buddy"},
    {"fast", "zoom"},
    {"love", "nuzzle"},
    {"happy", "purrfect"},
    {"goodbye", "hiss"}
};

void initTranslationDictionary() {
    // Optional: Initialize the dictionary or add more words here.
}

char* translateWord(const char *word) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(word, dictionary[i].english) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    // Return the original word if no translation is found.
    return strdup(word);
}

void translateSentence(const char *sentence, char *output) {
    char buffer[MAX_WORD_LEN];
    char *word;
    char *sentenceCopy = strdup(sentence);
    char *ptr = strtok(sentenceCopy, " ");
    output[0] = '\0'; // Initialize output string.

    while (ptr != NULL) {
        strcpy(buffer, ptr);
        char *translated = translateWord(buffer);
        strcat(output, translated);
        strcat(output, " "); // Add a space between words.
        free(translated); // Free the translated memory.
        ptr = strtok(NULL, " ");
    }

    free(sentenceCopy); // Clean up allocated memory.
}

void readInputFromFile(const char *filename, char *sentence) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file for reading");
        exit(EXIT_FAILURE);
    }
    fgets(sentence, MAX_WORD_LEN * 10, file); // Assuming sentence does not exceed 10 words.
    fclose(file);
}

void writeOutputToFile(const char *filename, const char *output) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s\n", output);
    fclose(file);
}

int main() {
    char inputSentence[MAX_WORD_LEN * 10];
    char outputSentence[MAX_WORD_LEN * 10];

    // Initialize the translation dictionary (if necessary).
    initTranslationDictionary();

    // Read input sentence from a file named "input.txt".
    readInputFromFile("input.txt", inputSentence);
    printf("Input Sentence: %s\n", inputSentence);

    // Translate the sentence.
    translateSentence(inputSentence, outputSentence);
    
    // Print the translated sentence to console.
    printf("Translated Sentence: %s\n", outputSentence);
    
    // Write the translated sentence to a file named "output.txt".
    writeOutputToFile("output.txt", outputSentence);
    
    return 0;
}