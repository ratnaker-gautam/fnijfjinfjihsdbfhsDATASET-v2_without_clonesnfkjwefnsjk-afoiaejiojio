//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_LANGUAGE_FILE "alien_language.txt"

struct AlienTranslator {
    char symbol;
    char translation[50];
};

void load_alien_language(struct AlienTranslator **translator_table, int size) {
    FILE *file = fopen(ALIEN_LANGUAGE_FILE, "r");
    char line[100];
    int index = 0;

    if (file == NULL) {
        printf("Error: Could not open alien language file.\n");
        exit(1);
    }

    *translator_table = malloc(sizeof(struct AlienTranslator) * size);

    while (fgets(line, sizeof(line), file) && index < size) {
        sscanf(line, "%c%s", &((*translator_table)[index].symbol), (*translator_table)[index].translation);
        index++;
    }

    fclose(file);
}

int main() {
    int num_translations = 20;
    struct AlienTranslator *translator_table;
    load_alien_language(&translator_table, num_translations);

    char alien_text[200];
    printf("Enter alien text: ");
    fgets(alien_text, sizeof(alien_text), stdin);

    for (int i = 0; i < strlen(alien_text); i++) {
        for (int j = 0; j < num_translations; j++) {
            if (alien_text[i] == translator_table[j].symbol) {
                printf("%s ", translator_table[j].translation);
                break;
            }
        }
    }

    printf("\n");

    free(translator_table);

    return 0;
}