//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 20
#define MAX_LINE_LEN 100
#define MAX_LINES 1000

char *lines[MAX_LINES];
int num_lines;

void read_file(FILE *fp) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LEN) {
                word = strtok(NULL, " ");
                continue;
            }
            int i = 0;
            while (lines[i]!= NULL) {
                i++;
            }
            lines[i] = strdup(word);
            num_lines++;
            word = strtok(NULL, " ");
        }
    }
}

void search_word(char *word) {
    int i = 0;
    while (lines[i]!= NULL) {
        if (strcmp(word, lines[i]) == 0) {
            printf("%s found at line %d\n", word, i+1);
            return;
        }
        i++;
    }
    printf("%s not found\n", word);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <filename> <word>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: %s not found\n", argv[1]);
        return 1;
    }
    read_file(fp);
    fclose(fp);
    char *word = argv[2];
    search_word(word);
    return 0;
}