//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_WORD_NUM 1000

char input_line[MAX_LINE_SIZE];
char word_array[MAX_WORD_NUM][MAX_WORD_SIZE];
int word_count;

void read_input_file(FILE *input_file) {
    char *word;
    while (fgets(input_line, MAX_LINE_SIZE, input_file)!= NULL) {
        word = strtok(input_line, " ");
        while (word!= NULL) {
            if (word_count >= MAX_WORD_NUM) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(word_array[word_count], word);
            word_count++;
            word = strtok(NULL, " ");
        }
    }
}

void process_input() {
    char *word;
    int i;
    for (i = 0; i < word_count; i++) {
        word = word_array[i];
        if (strlen(word) > MAX_WORD_SIZE) {
            printf("Error: Word exceeds maximum size.\n");
            exit(1);
        }
        if (!isalpha(word[0])) {
            printf("Error: Word must start with a letter.\n");
            exit(1);
        }
        if (!isalpha(word[strlen(word) - 1])) {
            printf("Error: Word must end with a letter.\n");
            exit(1);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Cannot open input file.\n");
        exit(1);
    }
    read_input_file(input_file);
    fclose(input_file);
    process_input();
    FILE *output_file;
    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Cannot open output file.\n");
        exit(1);
    }
    fprintf(output_file, "Number of words: %d\n", word_count);
    for (int i = 0; i < word_count; i++) {
        fprintf(output_file, "Word %d: %s\n", i+1, word_array[i]);
    }
    fclose(output_file);
    return 0;
}