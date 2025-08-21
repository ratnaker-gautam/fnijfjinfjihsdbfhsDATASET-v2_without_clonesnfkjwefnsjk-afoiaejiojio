//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 1000
#define MAX_LEN 50
char words[MAX_WORDS][MAX_LEN];
int count = 0, apple_count = 0;
void process_line(char *line) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        int len = strlen(token);
        if (len > 5 && strcmp(token, "apple") == 0) {
            apple_count++;
        }
        int i;
        for (i = 0; i < count; i++) {
            if (strcmp(words[i], token) == 0) {
                break;
            }
        }
        if (i == count) {
            strcpy(words[count], token);
            count++;
            if (count >= MAX_WORDS) {
                fprintf(stderr, "Error: too many unique words in file!\n");
                exit(1);
            }
        }
        token = strtok(NULL, " ");
    }
}
int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        process_line(line);
    }
    fclose(fp);
    printf("Total words: %d\n", count);
    printf("Apple count: %d\n", apple_count);
    if (apple_count > 10) {
        printf("\n%s!\n", apple_count > 100 ? "Wow, there are SURPRISELY many apples in this file!" : "There are SURPRISEDLY many apples in this file!");
    }
    return 0;
}