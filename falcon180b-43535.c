//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

int main(int argc, char **argv) {
    char *filename;
    FILE *file;
    char line[1000];
    char *delimiters = ",.?!;:\"'";
    word_t words[MAX_WORDS];
    int num_words = 0;
    int i, j, k;

    if (argc < 2) {
        printf("Please enter a filename as an argument.\n");
        return 1;
    }

    filename = argv[1];
    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                for (j = 0; j < strlen(delimiters); j++) {
                    if (line[i+j] == delimiters[j]) {
                        words[num_words].word[k] = line[i];
                        k++;
                        if (k == MAX_WORD_LENGTH) {
                            break;
                        }
                    }
                }
                if (k > 0) {
                    words[num_words].word[k] = '\0';
                    num_words++;
                    k = 0;
                }
            }
        }
    }

    fclose(file);

    printf("Number of words: %d\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}