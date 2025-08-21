//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void process_sentence(char* sentence, int length, struct word_count* word_counts) {
    char word[MAX_WORD_LENGTH];
    int i = 0;
    while (i < length) {
        if (isalpha(sentence[i])) {
            memset(word, 0, sizeof(word));
            strncat(word, sentence + i, 1);
            while (isalpha(sentence[i]) && i < length) {
                strncat(word, sentence + i, 1);
                i++;
            }
            i--;
            if (strlen(word) > 0) {
                for (int j = 0; j < MAX_WORD_LENGTH; j++) {
                    if (word_counts[j].word[j] == 0) {
                        strcpy(word_counts[j].word, word);
                        word_counts[j].count = 1;
                        break;
                    }
                }
            }
        }
        i++;
    }
}

int main(int argc, char** argv) {
    char* input_file = argv[1];
    FILE* fp = fopen(input_file, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char sentence[MAX_SENTENCE_LENGTH];
    int sentence_length;

    struct word_count word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    while (fgets(sentence, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        sentence_length = strlen(sentence);
        process_sentence(sentence, sentence_length, word_counts);
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    fclose(fp);
    return 0;
}