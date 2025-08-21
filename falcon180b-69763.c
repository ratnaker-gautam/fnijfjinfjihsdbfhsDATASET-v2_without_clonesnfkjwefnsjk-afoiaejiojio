//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

int main(int argc, char *argv[]) {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int character_count = 0;
    int sentence_count = 0;

    if (argc < 2) {
        printf("Please provide a filename as an argument.\n");
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        sentence_count++;
        character_count += strlen(sentence);

        char *token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            word_count++;

            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Warning: Word is too long - \"%s\".\n", token);
            } else {
                strcpy(word, token);
                word[word_length] = '\0';

                if (isalpha(word[0])) {
                    printf("%s (%d characters)\n", word, word_length);
                }
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    printf("Total words: %d\n", word_count);
    printf("Total characters: %d\n", character_count);
    printf("Total sentences: %d\n", sentence_count);

    fclose(file);

    return 0;
}