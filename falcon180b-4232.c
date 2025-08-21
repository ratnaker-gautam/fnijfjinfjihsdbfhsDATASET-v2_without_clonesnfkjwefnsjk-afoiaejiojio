//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000000
#define WORD_LEN 10

struct Word {
    char word[WORD_LEN];
    int is_spam;
};

char* read_words_file(char* filename, struct Word* words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (strlen(word) > WORD_LEN) {
                printf("Error: word '%s' is too long\n", word);
                exit(1);
            }
            strcpy(words->word, word);
            words++;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
    return filename;
}

int main() {
    struct Word words[MAX_WORDS];
    char* words_file = read_words_file("words.txt", words);

    char* input_file = "input.txt";
    FILE* input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error: could not open file %s\n", input_file);
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), input)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].is_spam = 1;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                printf("Unknown word: %s\n", word);
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(input);

    int total_spam = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].is_spam) {
            printf("Spam word: %s\n", words[i].word);
            total_spam++;
        }
    }

    printf("Total spam words: %d\n", total_spam);

    return 0;
}