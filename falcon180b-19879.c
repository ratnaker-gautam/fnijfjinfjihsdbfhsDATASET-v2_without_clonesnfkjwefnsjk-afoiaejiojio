//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(char* sentence, int start, int end, WordCount* word_counts) {
    if (start >= end) return;
    char word[MAX_WORD_LENGTH];
    int length = end - start;
    strncpy(word, sentence + start, length);
    word[length] = '\0';
    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        } else {
            word[i] = '\0';
        }
    }
    int index = hash(word);
    word_counts[index].count++;
}

int hash(char* word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_WORDS;
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char sentence[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORDS] = {{'\0'}};

    while (fgets(sentence, MAX_WORD_LENGTH, file)!= NULL) {
        int length = strlen(sentence);
        for (int i = 0; i < length; i++) {
            if (isspace(sentence[i])) {
                add_word(sentence, 0, i, word_counts);
                add_word(sentence, i + 1, length, word_counts);
            }
        }
    }

    print_word_counts(word_counts);

    fclose(file);
    return 0;
}