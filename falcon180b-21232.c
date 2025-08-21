//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 5000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

int compare_words(const void *a, const void *b)
{
    word_t *word_a = (word_t *)a;
    word_t *word_b = (word_t *)b;

    return strcmp(word_a->word, word_b->word);
}

void add_word(word_t *word_array, int num_words, char *word)
{
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(word_array[i].word, word) == 0) {
            word_array[i].frequency++;
            return;
        }
    }

    if (num_words >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words reached\n");
        exit(1);
    }

    strcpy(word_array[num_words].word, word);
    word_array[num_words].frequency = 1;
    num_words++;
}

void print_word_array(word_t *word_array, int num_words)
{
    qsort(word_array, num_words, sizeof(word_t), compare_words);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_array[i].word, word_array[i].frequency);
    }
}

int main()
{
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    word_t word_array[MAX_NUM_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);

        for (int i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[strcspn(word, " \t\n\r\f\v")] = '\0';
                add_word(word_array, num_words, word);
            }
        }
    }

    fclose(file);
    print_word_array(word_array, num_words);

    return 0;
}