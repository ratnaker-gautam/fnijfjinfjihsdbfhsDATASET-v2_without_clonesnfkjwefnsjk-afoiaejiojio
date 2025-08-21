//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_spam;
} Word;

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    Word words[MAX_WORDS];

    file = fopen("spam_data.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " ");

        while (token!= NULL) {
            strcpy(word, token);

            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].is_spam = 1;
                    break;
                }
            }

            if (num_words < MAX_WORDS) {
                strcpy(words[num_words].word, word);
                words[num_words].is_spam = 0;
                num_words++;
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Enter a message to check for spam:\n");

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char *token = strtok(line, " ");

        while (token!= NULL) {
            strcpy(word, token);

            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    if (words[i].is_spam) {
                        printf("%s is a spam word.\n", word);
                    }
                    break;
                }
            }

            token = strtok(NULL, " ");
        }
    }

    return 0;
}