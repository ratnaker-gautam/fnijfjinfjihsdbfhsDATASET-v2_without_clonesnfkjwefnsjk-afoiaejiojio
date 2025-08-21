//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct cat_word {
    char *word;
    int count;
};

void read_file(FILE *fp, struct cat_word *words, int max_words) {
    char buffer[1024];
    char word[1024];
    int i = 0;
    while (fgets(buffer, sizeof(buffer), fp)) {
        char *p = strtok(buffer, ",.?!;:");
        while (p) {
            strcpy(word, p);
            for (int j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            struct cat_word *found = NULL;
            for (int k = 0; k < i; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    found = &words[k];
                    break;
                }
            }
            if (found == NULL) {
                if (i >= max_words) {
                    printf("Error: too many words!\n");
                    exit(1);
                }
                found = &words[i++];
                strcpy(found->word, word);
                found->count = 1;
            } else {
                found->count++;
            }
            p = strtok(NULL, ",.?!;:");
        }
    }
}

void print_words(struct cat_word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE *input_fp = fopen(argv[1], "r");
    if (input_fp == NULL) {
        printf("Error: cannot open input file!\n");
        return 1;
    }
    FILE *output_fp = fopen(argv[2], "w");
    if (output_fp == NULL) {
        printf("Error: cannot open output file!\n");
        fclose(input_fp);
        return 1;
    }
    int max_words = 1000;
    struct cat_word words[max_words];
    read_file(input_fp, words, max_words);
    fclose(input_fp);
    for (int i = 0; i < max_words; i++) {
        if (words[i].word!= NULL) {
            fprintf(output_fp, "%s %d\n", words[i].word, words[i].count);
        }
    }
    fclose(output_fp);
    return 0;
}