//Falcon-180B DATASET v1.0 Category: Text processing ; Style: sophisticated
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_NUM_WORDS 1000

char *words[MAX_NUM_WORDS];
int num_words = 0;

void process_line(char *line) {
    char *word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        if (num_words >= MAX_NUM_WORDS) {
            printf("Error: Too many words in line.\n");
            exit(1);
        }
        words[num_words++] = word;
        word = strtok(NULL, " \t\n\r\f\v");
    }
}

void process_file(FILE *file) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        process_line(line);
    }
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: No input file specified.\n");
        exit(1);
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        exit(1);
    }
    process_file(file);
    print_words();
    fclose(file);
    return 0;
}