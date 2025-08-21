//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ALIEN_LANGUAGE_LENGTH 26
#define EARTH_LANGUAGE_LENGTH 26
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char alien[ALIEN_LANGUAGE_LENGTH];
    char earth[EARTH_LANGUAGE_LENGTH];
} DictionaryEntry;

DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
int dictionarySize = 0;

void loadDictionary() {
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }
    
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char *alien = strtok(line, " ");
        char *earth = strtok(NULL, "\n");
        if (alien != NULL && earth != NULL) {
            strcpy(dictionary[dictionarySize].alien, alien);
            strcpy(dictionary[dictionarySize].earth, earth);
            dictionarySize++;
        }
    }
    
    fclose(file);
}

char *translateAlienToEarth(char *alien) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(dictionary[i].alien, alien) == 0) {
            return dictionary[i].earth;
        }
    }
    return NULL;
}

char *translateEarthToAlien(char *earth) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(dictionary[i].earth, earth) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL;
}

int main() {
    loadDictionary();
    
    char *alienWord = "XXYYZZ";
    char *earthWord = translateAlienToEarth(alienWord);
    if (earthWord != NULL) {
        printf("Earth translation: %s\n", earthWord);
    } else {
        printf("No earth translation found for %s\n", alienWord);
    }
    
    return 0;
}