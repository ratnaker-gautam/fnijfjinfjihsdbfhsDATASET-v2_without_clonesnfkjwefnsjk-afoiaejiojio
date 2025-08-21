//Falcon-180B DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_sentences(FILE *input_file, char *sentence) {
    char ch;
    int i = 0;

    while ((ch = fgetc(input_file))!= EOF) {
        if (ch == '.' || ch == '?' || ch == '!') {
            sentence[i] = '\0';
            i = 0;
        } else if (isalpha(ch)) {
            sentence[i++] = tolower(ch);
        }
    }

    if (i > 0) {
        sentence[i] = '\0';
    }
}

void count_words(char *sentence, WordCount words[]) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (isalpha(word[i])) {
                break;
            }
        }
        if (i > 0) {
            strncpy(words[hash(word) % MAX_WORD_LENGTH].word, word, i);
            words[hash(word) % MAX_WORD_LENGTH].count++;
        }
        word = strtok(NULL, " ");
    }
}

int hash(char *word) {
    int sum = 0;
    while (*word) {
        sum += *word;
        word++;
    }
    return sum % MAX_WORD_LENGTH;
}

void print_word_counts(WordCount words[]) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        count_words(sentence, words);
    }

    fclose(input_file);

    print_word_counts(words);

    return 0;
}