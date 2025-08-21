//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 30

typedef struct {
    int length;
    char word[MAX_WORD_LENGTH];
} Word;

void read_file(FILE* file, char* sentence, int* length) {
    char c;
    int i = 0;
    while ((c = fgetc(file))!= EOF && i < MAX_SENTENCE_LENGTH - 1) {
        if (isalpha(c)) {
            sentence[i] = tolower(c);
            i++;
        }
    }
    sentence[i] = '\0';
    *length = i;
}

void tokenize(char* sentence, Word* words, int* num_words) {
    int i = 0, j = 0;
    while (i < strlen(sentence)) {
        if (isalpha(sentence[i])) {
            words[j].length = 0;
            while (isalpha(sentence[i]) && j < MAX_WORDS - 1) {
                strncat(words[j].word, &sentence[i], 1);
                i++;
                words[j].length++;
            }
            j++;
        } else {
            i++;
        }
    }
    *num_words = j;
}

void find_most_frequent_word(Word* words, int num_words, char* result) {
    int max_frequency = 0, current_frequency = 0;
    char most_frequent_word[MAX_WORD_LENGTH];
    for (int i = 0; i < num_words; i++) {
        current_frequency = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                current_frequency++;
            }
        }
        if (current_frequency > max_frequency) {
            max_frequency = current_frequency;
            strcpy(most_frequent_word, words[i].word);
        }
    }
    strcpy(result, most_frequent_word);
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    read_file(file, sentence, &length);
    Word words[MAX_WORDS];
    int num_words;
    tokenize(sentence, words, &num_words);
    char most_frequent_word[MAX_WORD_LENGTH];
    find_most_frequent_word(words, num_words, most_frequent_word);
    printf("Most frequent word: %s\n", most_frequent_word);
    fclose(file);
    return 0;
}