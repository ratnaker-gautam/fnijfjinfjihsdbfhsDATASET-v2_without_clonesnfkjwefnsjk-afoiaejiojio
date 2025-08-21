//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20
#define EBOOK_FILE "ebook.txt"

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_ebook(FILE *ebook_file, struct word_count words[], int *num_words) {
    char ch;
    int i = 0;
    while ((ch = fgetc(ebook_file))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[0] = tolower(ch);
            int j = 1;
            while ((ch = fgetc(ebook_file))!= EOF && isalnum(ch)) {
                if (j < MAX_WORD_LENGTH) {
                    words[i].word[j++] = tolower(ch);
                }
            }
            words[i].word[j] = '\0';
            words[i].count = 1;
            i++;
        }
    }
    *num_words = i;
}

void print_word_counts(struct word_count words[], int num_words) {
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *ebook_file = fopen(EBOOK_FILE, "r");
    if (ebook_file == NULL) {
        printf("Error: Could not open ebook file.\n");
        return 1;
    }

    struct word_count words[MAX_WORDS];
    int num_words = 0;

    read_ebook(ebook_file, words, &num_words);

    print_word_counts(words, num_words);

    fclose(ebook_file);
    return 0;
}