//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char *words[MAX_WORDS];
int num_words = 0;

void read_file(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        token = strtok(line, ",\n");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in file.\n");
                exit(1);
            }
            words[num_words++] = strdup(token);
            token = strtok(NULL, ",\n");
        }
    }

    fclose(fp);
}

void sort_words() {
    int i, j;
    char *temp;

    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void write_words(char *filename) {
    FILE *fp;
    int i;

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    for (i = 0; i < num_words; i++) {
        fprintf(fp, "%s\n", words[i]);
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    read_file(argv[1]);
    sort_words();
    write_words(argv[2]);

    return 0;
}