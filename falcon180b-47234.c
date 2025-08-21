//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];
char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_conspiracies = 0;
int num_words = 0;

void generate_conspiracy(int index) {
    char *verb1, *verb2, *noun1, *noun2;
    char *adjective1, *adjective2;

    srand(time(NULL) + index);

    verb1 = words[rand() % num_words];
    verb2 = words[rand() % num_words];
    noun1 = words[rand() % num_words];
    noun2 = words[rand() % num_words];
    adjective1 = words[rand() % num_words];
    adjective2 = words[rand() % num_words];

    sprintf(conspiracies[index].name, "%s %s %s %s %s %s", verb1, adjective1, noun1, verb2, adjective2, noun2);
    sprintf(conspiracies[index].description, "The %s %s is secretly %s the %s %s with %s %s.", noun1, adjective1, verb1, noun2, adjective2, verb2, noun1);
}

void load_words(char *filename) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int i = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (i >= MAX_WORDS) {
            printf("Error: too many words in file '%s'.\n", filename);
            exit(1);
        }

        strcpy(words[i], line);
        i++;
    }

    num_words = i;

    fclose(file);
}

int main() {
    int i;

    load_words("words.txt");

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(i);
        num_conspiracies++;
    }

    printf("Random Conspiracy Theories:\n");
    for (i = 0; i < num_conspiracies; i++) {
        printf("%s: %s\n", conspiracies[i].name, conspiracies[i].description);
    }

    return 0;
}