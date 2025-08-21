//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 20
#define MAX_SENTENCE_SIZE 100
#define MAX_SENTENCES 100

char sentences[MAX_SENTENCES][MAX_SENTENCE_SIZE];
int sentence_count = 0;

void add_sentence(char* sentence) {
    if (sentence_count >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }
    strcpy(sentences[sentence_count], sentence);
    sentence_count++;
}

void translate_sentences() {
    int i, j, k;
    for (i = 0; i < sentence_count; i++) {
        char* sentence = sentences[i];
        char* word = strtok(sentence, " ");
        while (word!= NULL) {
            int word_size = strlen(word);
            if (word_size <= MAX_WORD_SIZE) {
                char* cat_word = malloc(word_size + 1);
                strcpy(cat_word, word);
                strcat(cat_word, "s");
                printf("%s ", cat_word);
            } else {
                printf("Error: Word is too long.\n");
                exit(1);
            }
            word = strtok(NULL, " ");
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_SENTENCE_SIZE];
    while (fgets(input, MAX_SENTENCE_SIZE, stdin)!= NULL) {
        add_sentence(input);
    }
    translate_sentences();
    return 0;
}