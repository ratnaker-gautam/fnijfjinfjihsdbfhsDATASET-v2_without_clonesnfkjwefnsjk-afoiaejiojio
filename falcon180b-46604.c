//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_NUM_WORDS 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_buffer[1024];
    int num_words = 0;
    struct word_count word_count_table[MAX_NUM_WORDS];

    if (argc < 2) {
        printf("Error: Please provide a file name as an argument.\n");
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        char *token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                fclose(input_file);
                return 1;
            }
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            strcpy(word_count_table[num_words].word, token);
            word_count_table[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word\t\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", word_count_table[i].word, word_count_table[i].count);
    }

    return 0;
}