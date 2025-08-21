//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_OUTPUT 256
#define DICTIONARY_SIZE 1000

typedef struct {
    char *english;
    char *alien;
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[DICTIONARY_SIZE];
    int size;
} Dictionary;

void initializeDictionary(Dictionary *dict) {
    dict->size = 0;
    
    // Sample alien translations (post-apocalyptic themed)
    dict->entries[dict->size++] = (DictionaryEntry){"hello", "gruk"};
    dict->entries[dict->size++] = (DictionaryEntry){"friend", "zarg"};
    dict->entries[dict->size++] = (DictionaryEntry){"danger", "kreez"};
    dict->entries[dict->size++] = (DictionaryEntry){"run", "brix"};
    dict->entries[dict->size++] = (DictionaryEntry){"food", "gorp"};
    dict->entries[dict->size++] = (DictionaryEntry){"water", "zul"};
    dict->entries[dict->size++] = (DictionaryEntry){"shelter", "nok"};
    dict->entries[dict->size++] = (DictionaryEntry){"help", "klox"};
    
    // Add more entries as needed for post-apocalyptic context
}

char* translateWord(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->entries[i].english, word) == 0) {
            return dict->entries[i].alien;
        }
    }
    return NULL; // If no translation found
}

void translateSentence(Dictionary *dict, const char *input, char *output) {
    char *token;
    char *strCopy = strdup(input);
    char delimiter[] = " ";
    output[0] = '\0'; // Start with an empty output string

    token = strtok(strCopy, delimiter);
    while (token != NULL) {
        char *translated = translateWord(dict, token);
        if (translated != NULL) {
            strcat(output, translated);
        } else {
            strcat(output, token); // Keep the original word if no translation found
        }
        strcat(output, " "); // Add a space after each translated word
        token = strtok(NULL, delimiter);
    }

    free(strCopy);
}

int main() {
    Dictionary dict;
    initializeDictionary(&dict);

    char input[MAX_INPUT];
    char output[MAX_OUTPUT];

    printf("In the ruins of civilization, the lost tongue speaks...\n");
    printf("Enter a sentence in English to translate to Alien Language (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove the trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Unraveling into the shadows...\n");
            break;
        }

        translateSentence(&dict, input, output);
        printf("Alien Translation: %s\n", output);
    }

    return 0;
}