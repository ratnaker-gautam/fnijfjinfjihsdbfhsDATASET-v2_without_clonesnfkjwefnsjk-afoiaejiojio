//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 500
#define DICTIONARY_SIZE 100

typedef struct {
    char *english;
    char *catLanguage;
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE];
int dictionarySize = 0;

void loadDictionary() {
    FILE *file = fopen("dict.txt", "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (dictionarySize >= DICTIONARY_SIZE) {
            fprintf(stderr, "Dictionary size limit reached.\n");
            break;
        }
        
        // Split line into English and Cat Language using comma
        char *english = strtok(line, ",");
        char *catLanguage = strtok(NULL, ",");
        
        // Strip newline character
        if (catLanguage) {
            char *newline = strchr(catLanguage, '\n');
            if (newline) {
                *newline = '\0';
            }
        }
        
        if (english && catLanguage) {
            dictionary[dictionarySize].english = strdup(english);
            dictionary[dictionarySize].catLanguage = strdup(catLanguage);
            dictionarySize++;
        }
    }
    fclose(file);
}

char* translateToCatLanguage(const char *word) {
    for (int i = 0; i < dictionarySize; ++i) {
        if (strcasecmp(dictionary[i].english, word) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return word; // Return the original word if not found
}

void translateLineToCatLanguage(const char *line, char *translatedLine) {
    char *word = strtok(strdup(line), " ");
    translatedLine[0] = '\0'; // Initialize the translated line
    
    while (word) {
        char *translation = translateToCatLanguage(word);
        strcat(translatedLine, translation);
        strcat(translatedLine, " "); // Add a space after the word
        word = strtok(NULL, " ");
    }
    
    // Remove the trailing space
    size_t len = strlen(translatedLine);
    if (len > 0) {
        translatedLine[len - 1] = '\0';
    }
}

int main() {
    loadDictionary();

    char line[MAX_LINE_LENGTH];
    char translatedLine[MAX_LINE_LENGTH];

    printf("Enter a line to translate to Cat Language (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(line, sizeof(line), stdin);
        
        if (strcasecmp(line, "exit\n") == 0) {
            break;
        }
        
        translateLineToCatLanguage(line, translatedLine);
        printf("Translated to Cat Language: %s\n", translatedLine);
    }

    // Free allocated memory
    for (int i = 0; i < dictionarySize; ++i) {
        free(dictionary[i].english);
        free(dictionary[i].catLanguage);
    }

    return 0;
}