//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LEN 20

char words[MAX_WORDS][MAX_LEN];
int num_words;

void load_words(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading words file!\n");
        exit(1);
    }

    char line[MAX_LEN];
    while (fgets(line, MAX_LEN, fp)!= NULL) {
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }
        strcpy(words[num_words], line);
        num_words++;
    }
    fclose(fp);
}

void generate_theory(int num_sentences) {
    srand(time(NULL));

    for (int i = 0; i < num_sentences; i++) {
        int sentence_len = rand() % 10 + 5; // sentence length between 5 and 14 words
        char sentence[sentence_len * MAX_LEN];

        sentence[0] = '\0';
        for (int j = 0; j < sentence_len; j++) {
            int word_index = rand() % num_words;
            strcat(sentence, words[word_index]);
            if (j < sentence_len - 1) {
                strcat(sentence, " ");
            }
        }

        printf("%s\n", sentence);
    }
}

int main() {
    load_words("words.txt");

    int num_sentences;
    printf("Enter the number of sentences to generate: ");
    scanf("%d", &num_sentences);

    generate_theory(num_sentences);

    return 0;
}