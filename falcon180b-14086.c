//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

typedef struct {
    char *word;
    int length;
} Word;

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    int numWords = 0;

    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open words.txt\n");
        return 1;
    }

    char line[MAX_LENGTH];
    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: too many words in words.txt\n");
            fclose(file);
            return 1;
        }

        words[numWords].word = strdup(line);
        words[numWords].length = strlen(line);

        numWords++;
    }

    fclose(file);

    char theory[MAX_LENGTH];
    printf("Generating conspiracy theory...\n");

    char *subject = words[rand() % numWords].word;
    char *object = words[rand() % numWords].word;
    char *verb = words[rand() % numWords].word;

    sprintf(theory, "Did you know that %s %s %s? It's a %s!", subject, verb, object, words[rand() % numWords].word);

    printf("Conspiracy theory: %s\n", theory);

    return 0;
}