//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]); // convert to lowercase
            }
        }
        if (strlen(line) > 0) {
            if (num_words >= MAX_WORDS) {
                printf("Error: maximum number of words reached.\n");
                exit(2);
            }
            strcpy(word_counts[num_words].word, line);
            word_counts[num_words].count = 1;
            num_words++;
        }
    }

    fclose(input_file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}