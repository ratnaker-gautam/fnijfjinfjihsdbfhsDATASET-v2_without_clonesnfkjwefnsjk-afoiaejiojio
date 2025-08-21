//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define NUM_WORDS_TO_CHECK 5
#define SPAM_THRESHOLD 3

char *get_word(char *line) {
    char *word = NULL;
    char *start = line;
    while (*start!= '\0' && isspace(*start)) {
        start++;
    }
    if (*start == '\0') {
        return NULL;
    }
    word = start;
    while (*word!= '\0' &&!isspace(*word)) {
        word++;
    }
    *word = '\0';
    return start;
}

int is_spam(char *line) {
    int count = 0;
    char *word = NULL;
    while ((word = get_word(line))!= NULL) {
        if (strcasecmp(word, "viagra") == 0 ||
            strcasecmp(word, "cialis") == 0 ||
            strcasecmp(word, "levitra") == 0 ||
            strcasecmp(word, "refinance") == 0 ||
            strcasecmp(word, "mortgage") == 0) {
            count++;
        }
        if (count >= SPAM_THRESHOLD) {
            return 1;
        }
    }
    return 0;
}

int main() {
    FILE *fp = fopen("spam.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (is_spam(line)) {
            printf("Spam detected in line: %s\n", line);
        }
    }
    fclose(fp);
    return 0;
}