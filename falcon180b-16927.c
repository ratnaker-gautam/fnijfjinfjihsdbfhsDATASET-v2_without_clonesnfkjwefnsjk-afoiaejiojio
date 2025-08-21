//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

char *sentence;
int sentence_length;
int num_words;
char **words;

void read_sentence(void) {
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence_length = strlen(sentence);
    sentence[sentence_length - 1] = '\0'; // remove newline character
    num_words = 0;
}

void tokenize_sentence(void) {
    char *word;
    char *delimiters = ".,!?;:\"'()[]{}<>-";
    word = strtok(sentence, delimiters);
    while (word!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: too many words in sentence.\n");
            exit(1);
        }
        if (strlen(word) >= MAX_WORD_LENGTH) {
            printf("Error: word is too long.\n");
            exit(1);
        }
        words[num_words++] = strdup(word);
        word = strtok(NULL, delimiters);
    }
}

void summarize_sentence(void) {
    int i, j, k;
    char *word;
    int freq[MAX_WORDS];
    memset(freq, 0, sizeof(freq));
    for (i = 0; i < num_words; i++) {
        word = words[i];
        for (j = 0; j < strlen(word); j++) {
            if (word[j] >= 'a' && word[j] <= 'z') {
                word[j] -= 'a' - 'A';
            }
        }
        for (k = 0; k < strlen(word); k++) {
            freq[k]++;
        }
    }
    printf("Summary:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (freq[i] > 0) {
            printf("%d %c\n", freq[i], i + 'a');
        }
    }
}

int main(int argc, char **argv) {
    sentence = malloc(MAX_SENTENCE_LENGTH);
    words = malloc(MAX_WORDS * sizeof(char *));
    read_sentence();
    tokenize_sentence();
    summarize_sentence();
    return 0;
}