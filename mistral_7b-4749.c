//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_CHAR 256
#define MAX_LINE 1024
#define MAX_WORD 100

typedef struct {
    char word[MAX_WORD];
    int length;
} Word;

Word words[MAX_WORD];
int num_words = 0;

void read_file(char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE];
    char word[MAX_WORD];
    int length;

    if (file == NULL) {
        printf("Could not open file: %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE, file) != NULL) {
        length = 0;
        char *token = strtok(line, " \t\n\r.,;:!?");
        while (token != NULL) {
            strcpy(words[num_words].word, token);
            length = strlen(token);
            words[num_words].length = length;
            num_words++;

            if (num_words >= MAX_WORD) {
                printf("Too many words in file: %s\n", filename);
                exit(1);
            }

            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(file);
}

void print_words() {
    int i;
    double sum = 0.0;
    double average_length;

    for (i = 0; i < num_words; i++) {
        sum += (double) words[i].length;

        printf("%d. %s (%d characters)\n", i+1, words[i].word, words[i].length);
    }

    average_length = sum / num_words;
    printf("\nAverage word length: %.2f\n", average_length);
}

int main(int argc, char *argv[]) {
    clock_t start, end;
    double time_spent;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_file(argv[1]);

    start = clock();
    print_words();
    end = clock();

    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nBenchmark results:\n");
    printf("Time spent: %.16f seconds\n", time_spent);

    return 0;
}