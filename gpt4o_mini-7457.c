//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256

typedef struct {
    char name[MAX_FIELD_LENGTH];
    char occupation[MAX_FIELD_LENGTH];
    char clue[MAX_FIELD_LENGTH];
} Character;

void parseLine(char *line, Character *character) {
    char *token;
    token = strtok(line, ",");
    if (token != NULL) strncpy(character->name, token, MAX_FIELD_LENGTH);
    
    token = strtok(NULL, ",");
    if (token != NULL) strncpy(character->occupation, token, MAX_FIELD_LENGTH);
    
    token = strtok(NULL, ",");
    if (token != NULL) strncpy(character->clue, token, MAX_FIELD_LENGTH);
}

void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    Character character;

    printf("=========================\n");
    printf("  THE SHERLOCK HOLMES\n");
    printf("   CSV CHARACTER READER\n");
    printf("=========================\n\n");

    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        parseLine(line, &character);
        
        printf("Character: %s\n", character.name);
        printf("Occupation: %s\n", character.occupation);
        printf("Clue: %s\n", character.clue);
        printf("-------------------------\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readCSV(argv[1]);
    printf("The characters have been recorded! Now to deduce their mysteries...\n");

    return EXIT_SUCCESS;
}