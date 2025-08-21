//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Alan Turing
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 100
#define MAX_SENTENCE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void initialize_word_count_table(WordCount *table) {
    for (int i = 0; i < 26; i++) {
        table[i].word[0] = (char) (i + 'a');
        table[i].word[1] = '\0';
        table[i].count = 0;
    }
    table[26].word[0] = '\0';
    table[26].count = 0;
}

void process_word(char *word, WordCount *table) {
    char first_letter = tolower(word[0]);
    int index = first_letter - 'a';
    if (index >= 0 && index < 26) {
        table[index].count++;
    } else {
        table[26].count++;
    }
}

void print_word_count_table(WordCount *table) {
    printf("Word count:\n");
    for (int i = 0; i < 27; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_SIZE];
    printf("Enter a sentence:\n");
    fgets(sentence, MAX_SENTENCE_SIZE, stdin);

    WordCount table[27];
    initialize_word_count_table(table);

    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        process_word(word, table);
        word = strtok(NULL, " ");
    }

    print_word_count_table(table);

    return 0;
}