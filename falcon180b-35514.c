//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} Word;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int num_words = 0;
    Word words[MAX_WORDS];

    // Open the file for reading
    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Read each line of the file and store it in a Word struct
    while (fgets(line, sizeof(line), file)) {
        if (num_words >= MAX_WORDS) {
            printf("Error: too many words in file.\n");
            return 1;
        }
        strcpy(words[num_words].word, line);
        num_words++;
    }

    // Close the file
    fclose(file);

    // Prompt the user for a sentence to translate
    printf("Enter a sentence to translate:\n");
    fgets(line, sizeof(line), stdin);

    // Parse the sentence and translate each word
    char *sentence = strtok(line, " ");
    while (sentence!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(sentence, words[i].word) == 0) {
                printf("%s -> %s\n", sentence, words[i].translation);
                break;
            }
        }
        if (i == num_words) {
            printf("Error: unknown word '%s'.\n", sentence);
        }
        sentence = strtok(NULL, " ");
    }

    return 0;
}