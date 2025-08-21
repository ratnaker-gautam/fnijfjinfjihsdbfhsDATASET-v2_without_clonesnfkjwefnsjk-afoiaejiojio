//Falcon-180B DATASET v1.0 Category: File handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_words_from_file(FILE *file, WordCount *word_counts) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        int index = 0;
        while (index < MAX_WORDS && word_counts[index].word[0]!= '\0') {
            index++;
        }
        if (index == MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }
        strcpy(word_counts[index].word, word);
        word_counts[index].count = 1;
    }
}

void print_word_counts(WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *input_file;
    char filename[100];
    printf("Enter the filename: ");
    scanf("%s", filename);
    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));
    read_words_from_file(input_file, word_counts);
    fclose(input_file);
    struct tm *current_time;
    time_t now = time(NULL);
    current_time = localtime(&now);
    char timestamp[100];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d_%H-%M-%S", current_time);
    char output_filename[100];
    sprintf(output_filename, "%s_word_counts_%s.txt", filename, timestamp);
    FILE *output_file;
    output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        printf("Error: Could not create output file.\n");
        exit(1);
    }
    print_word_counts(word_counts);
    fprintf(output_file, "Word Counts:\n");
    print_word_counts(word_counts);
    fprintf(output_file, "\n");
    fclose(output_file);
    printf("Word counts printed to file '%s'.\n", output_filename);
    return 0;
}