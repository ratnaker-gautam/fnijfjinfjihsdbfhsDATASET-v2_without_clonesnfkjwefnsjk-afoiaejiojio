//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_SIZE 20

typedef struct {
    char word[WORD_SIZE];
    int count;
} WordCount;

void read_file(FILE *file, WordCount *word_counts) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word_counts[i].word[0] = toupper(ch);
            int j = 1;
            while ((ch = fgetc(file))!= EOF && isalpha(ch)) {
                word_counts[i].word[j++] = toupper(ch);
            }
            word_counts[i].word[j] = '\0';
            word_counts[i].count = 1;
            i++;
        }
    }
}

void write_file(FILE *file, WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            fprintf(file, "%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    read_file(file, word_counts);

    fclose(file);

    FILE *output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not create output file.\n");
        return 1;
    }

    write_file(output_file, word_counts);

    fclose(output_file);

    return 0;
}