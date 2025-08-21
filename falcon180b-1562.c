//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
} WordFrequency;

typedef struct {
    int size;
    WordFrequency words[MAX_WORDS];
} WordFrequencyTable;

void init_word_frequency_table(WordFrequencyTable *table) {
    table->size = 0;
}

int add_word(WordFrequencyTable *table, const char *word) {
    int i;

    for (i = 0; i < table->size; i++) {
        if (strcmp(table->words[i].word, word) == 0) {
            table->words[i].frequency++;
            return 1;
        }
    }

    if (table->size >= MAX_WORDS) {
        return 0;
    }

    strcpy(table->words[table->size].word, word);
    table->words[table->size].frequency = 1;
    table->size++;

    return 1;
}

void print_word_frequency_table(const WordFrequencyTable *table) {
    int i;

    for (i = 0; i < table->size; i++) {
        printf("%s: %d\n", table->words[i].word, table->words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH + 1];
    WordFrequencyTable table;

    init_word_frequency_table(&table);

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if ((fp = fopen(argv[1], "r")) == NULL) {
        printf("Error: Cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            word[1] = '\0';

            while ((ch = fgetc(fp))!= EOF && isalnum(ch)) {
                strcat(word, &ch);
            }

            add_word(&table, word);
        }
    }

    fclose(fp);

    print_word_frequency_table(&table);

    return 0;
}