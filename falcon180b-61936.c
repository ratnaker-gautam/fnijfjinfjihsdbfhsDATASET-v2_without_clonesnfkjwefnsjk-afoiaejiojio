//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

void load_words(word_t words[MAX_WORDS], const char *filename) {
    FILE *fp;
    char line[1024];
    char *word;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: too many words in file '%s'\n", filename);
                exit(1);
            }
            strcpy(words[i].word, word);
            words[i].count = 0;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    word_t words[MAX_WORDS];
    load_words(words, argv[1]);

    char input_buffer[1024];
    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        char *input_ptr = input_buffer;
        while (*input_ptr!= '\0') {
            if (isalpha(*input_ptr)) {
                int word_index = -1;
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, input_ptr) == 0) {
                        word_index = i;
                        break;
                    }
                }
                if (word_index == -1) {
                    printf("Alien: ");
                } else {
                    printf("%s", words[word_index].word);
                }
                input_ptr += strlen(words[word_index].word);
            } else {
                printf("%c", *input_ptr);
                input_ptr++;
            }
        }
        printf("\n");
    }

    return 0;
}