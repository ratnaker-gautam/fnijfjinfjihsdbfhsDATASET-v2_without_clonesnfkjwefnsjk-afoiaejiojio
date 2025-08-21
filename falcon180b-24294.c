//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 30
#define MIN_WORD_LENGTH 3

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void initialize_word_counts(struct word_count *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }
}

void add_to_word_count(struct word_count *word_counts, char *word) {
    int length = strlen(word);
    if (length >= MIN_WORD_LENGTH && length <= MAX_WORD_LENGTH) {
        int index = hash(word);
        word_counts[index].count++;
    }
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_WORDS;
}

void print_word_counts(struct word_count *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    struct word_count word_counts[MAX_WORDS];
    initialize_word_counts(word_counts);

    char *filename = "spam_emails.txt";
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            add_to_word_count(word_counts, word);
            word = strtok(NULL, " \n\r\t");
        }
    }
    fclose(file);

    print_word_counts(word_counts);
    return 0;
}