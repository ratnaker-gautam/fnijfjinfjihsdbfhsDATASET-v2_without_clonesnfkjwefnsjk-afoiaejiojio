//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char* argv[]) {
    FILE* input_file = NULL;
    char input_line[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(input_line, MAX_WORD_LENGTH, input_file)!= NULL) {
        char* word = strtok(input_line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in file\n");
                fclose(input_file);
                return 1;
            }
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
            word = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}