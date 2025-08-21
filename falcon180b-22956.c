//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void count_words(char *filename, struct word_count *word_counts) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (word[i] >= 'A' && word[i] <= 'Z') {
                    word[i] += 'a' - 'A';
                }
            }
            for (int i = 0; i < MAX_WORD_LENGTH; i++) {
                if (word[i] == 0) {
                    word[i] = '\0';
                    break;
                }
            }
            int index = hash(word);
            if (word_counts[index].word[0] == '\0') {
                strcpy(word_counts[index].word, word);
            }
            word_counts[index].count++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += word[i];
    }
    return sum % MAX_WORDS;
}

void print_word_counts(struct word_count *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    struct word_count word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    count_words(argv[1], word_counts);
    print_word_counts(word_counts);

    return 0;
}