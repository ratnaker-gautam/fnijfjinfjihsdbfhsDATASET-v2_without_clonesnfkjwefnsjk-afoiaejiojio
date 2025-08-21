//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char input_buffer[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word_count word_counts[MAX_NUM_WORDS];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(input_buffer, MAX_WORD_LENGTH, input_file)!= NULL) {
        char *word_start = input_buffer;
        while (*word_start!= '\0' &&!isspace(*word_start)) {
            word_start++;
        }
        int word_length = word_start - input_buffer;
        if (word_length > 0) {
            strncpy(word_counts[num_words].word, input_buffer, MAX_WORD_LENGTH);
            word_counts[num_words].word[word_length] = '\0';
            word_counts[num_words].count++;
            num_words++;
        }
        if (num_words == MAX_NUM_WORDS) {
            break;
        }
    }

    fclose(input_file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}