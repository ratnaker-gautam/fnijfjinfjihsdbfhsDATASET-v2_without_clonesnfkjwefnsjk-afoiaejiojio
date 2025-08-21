//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10
#define SPAM_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
    float frequency;
} WordFrequency;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int words_count = 0;
    WordFrequency words[MAX_WORDS];
    int i;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                exit(1);
            }

            int j;
            for (j = 0; j < strlen(token); j++) {
                if (!isalpha(token[j])) {
                    token[j] = '\0';
                    break;
                }
            }

            strcpy(word, token);
            for (j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }

            i = 0;
            while (i < words_count) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
                i++;
            }

            if (i == words_count) {
                strcpy(words[words_count].word, word);
                words[words_count].count = 1;
                words_count++;
            }

            token = strtok(NULL, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        }
    }

    fclose(file);

    int spam_count = 0;
    float spam_frequency = 0.0;

    for (i = 0; i < words_count; i++) {
        if (words[i].count > 1) {
            spam_count++;
            spam_frequency += words[i].frequency;
        }
    }

    if (spam_count > 0) {
        printf("Spam detected.\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}