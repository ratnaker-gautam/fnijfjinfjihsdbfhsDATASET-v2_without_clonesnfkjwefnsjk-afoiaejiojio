//Falcon-180B DATASET v1.0 Category: Text processing ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_text(char* text, WordCount* counts, int num_counts) {
    char* token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_counts; i++) {
            if (strcmp(token, counts[i].word) == 0) {
                counts[i].count++;
                break;
            }
        }
        if (i == num_counts) {
            if (num_counts >= MAX_SENTENCES) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strncpy(counts[num_counts].word, token, MAX_WORD_LENGTH);
            counts[num_counts].word[MAX_WORD_LENGTH-1] = '\0';
            counts[num_counts].count = 1;
            num_counts++;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    WordCount counts[MAX_SENTENCES];
    int num_counts = 0;

    char line[1024];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        process_text(line, counts, num_counts);
    }

    fclose(input_file);

    printf("Word counts:\n");
    for (int i = 0; i < num_counts; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }

    return 0;
}