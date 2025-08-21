//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 80

char *words[MAX_WORDS];
int num_words;

void read_words(char *filename) {
    FILE *file;
    char line[MAX_SENTENCE_LENGTH];
    char *token;
    int i = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            words[i++] = strdup(token);
            if (i >= MAX_WORDS) {
                printf("Too many words in file.\n");
                exit(1);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    num_words = i;
    fclose(file);
}

void generate_sentence(int length) {
    int i;
    char *sentence = malloc(length + 1);

    for (i = 0; i < length; i++) {
        int word_index = rand() % num_words;
        strncat(sentence, words[word_index], 1);
    }

    printf("%s\n", sentence);
    free(sentence);
}

int main() {
    char *filename = "romeo_and_juliet.txt";
    read_words(filename);

    int sentence_length;
    printf("Enter the length of the sentence you want to generate: ");
    scanf("%d", &sentence_length);

    generate_sentence(sentence_length);

    return 0;
}