//Falcon-180B DATASET v1.0 Category: Educational ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *fp, char *filename) {
    char line[MAX_LINE_SIZE];
    char *word;
    int count = 0;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        count = 0;
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            count++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
        printf("Line %d has %d words.\n", count, count);
    }
}

void count_words(char *filename) {
    FILE *fp;
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    read_file(fp, filename);

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    count_words(argv[1]);

    return 0;
}