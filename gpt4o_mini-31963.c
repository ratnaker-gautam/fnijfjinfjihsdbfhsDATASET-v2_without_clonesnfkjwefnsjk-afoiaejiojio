//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define ALIEN_LANG_SIZE 26

// Function to initialize the alien language map
void initializeAlienMap(char alienMap[ALIEN_LANG_SIZE][2]) {
    char englishAlphabet[] = "abcdefghijklmnopqrstuvwxyz";
    char alienAlphabet[] = "zxywvutsrqponmlkjihgfedcba"; // A simple reverse mapping for demonstration

    for (int i = 0; i < ALIEN_LANG_SIZE; i++) {
        alienMap[i][0] = englishAlphabet[i];
        alienMap[i][1] = alienAlphabet[i];
    }
}

// Function to convert English text to Alien language
void convertToAlien(char *input, char *output, char alienMap[ALIEN_LANG_SIZE][2]) {
    for (int i = 0; input[i] != '\0'; i++) {
        char currentChar = input[i];

        // Check if character is a lowercase letter
        if (currentChar >= 'a' && currentChar <= 'z') {
            for (int j = 0; j < ALIEN_LANG_SIZE; j++) {
                if (currentChar == alienMap[j][0]) {
                    output[i] = alienMap[j][1];
                    break;
                }
            }
        } else {
            // For other characters, simply copy them
            output[i] = currentChar;
        }
    }
    output[strlen(input)] = '\0'; // Null terminate the output string
}

// Function to read input text from a file
int readInputFromFile(const char *filename, char *inputText) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        return -1;
    }

    if (fgets(inputText, MAX_LENGTH, file) == NULL) {
        fprintf(stderr, "Error reading from file %s\n", filename);
        fclose(file);
        return -1;
    }

    fclose(file);
    return 0;
}

// Function to write the output text to a file
int writeOutputToFile(const char *filename, const char *outputText) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        return -1;
    }

    if (fputs(outputText, file) == EOF) {
        fprintf(stderr, "Error writing to file %s\n", filename);
        fclose(file);
        return -1;
    }

    fclose(file);
    return 0;
}

// Main function to handle the translation process
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char alienMap[ALIEN_LANG_SIZE][2];
    initializeAlienMap(alienMap);

    char inputText[MAX_LENGTH];
    char outputText[MAX_LENGTH];

    // Read input from the file
    if (readInputFromFile(argv[1], inputText) != 0) {
        return EXIT_FAILURE;
    }

    // Convert to Alien language
    convertToAlien(inputText, outputText, alienMap);

    // Write output to the file
    if (writeOutputToFile(argv[2], outputText) != 0) {
        return EXIT_FAILURE;
    }

    printf("Translation completed successfully. Check the output file: %s\n", argv[2]);
    return EXIT_SUCCESS;
}