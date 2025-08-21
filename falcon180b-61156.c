//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} word_t;

typedef struct {
    int count;
    word_t words[MAX_WORDS];
} dictionary_t;

dictionary_t load_dictionary(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening dictionary file\n");
        exit(1);
    }

    dictionary_t dict = {0};
    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (dict.count >= MAX_WORDS) {
                printf("Dictionary is full\n");
                exit(1);
            }

            word_t w = {strdup(word), strdup("meow")};
            dict.words[dict.count++] = w;

            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);
    return dict;
}

void translate_sentence(const char *sentence, dictionary_t dict) {
    char *token = strtok(sentence, " \t\r\n");
    while (token!= NULL) {
        int i;
        for (i = 0; i < dict.count; i++) {
            if (strcmp(token, dict.words[i].english) == 0) {
                printf("%s ", dict.words[i].cat);
                break;
            }
        }

        if (i == dict.count) {
            printf("%s ", token);
        }

        token = strtok(NULL, " \t\r\n");
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <sentence>\n", argv[0]);
        exit(1);
    }

    dictionary_t dict = load_dictionary(argv[1]);
    translate_sentence(argv[2], dict);

    for (int i = 0; i < dict.count; i++) {
        free(dict.words[i].english);
        free(dict.words[i].cat);
    }

    return 0;
}