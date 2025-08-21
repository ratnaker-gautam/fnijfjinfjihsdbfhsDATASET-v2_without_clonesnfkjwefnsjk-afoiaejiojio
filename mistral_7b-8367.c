//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 50
#define MAX_KEYWORDS 10
#define KEYWORD_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char keywords[MAX_KEYWORDS][KEYWORD_LENGTH];
    int num_keywords;
} Candidate;

bool is_keyword(char c, char *keywords) {
    for (int i = 0; i < strlen(keywords); i++) {
        if (tolower(c) == tolower(keywords[i])) {
            return true;
        }
    }
    return false;
}

void parse_line(char line[], Candidate *candidate) {
    char *token = strtok(line, " :\t\n");
    strcpy(candidate->name, token);

    token = strtok(NULL, " ,\t\n");
    int i = 0;
    while (token != NULL) {
        if (i >= MAX_KEYWORDS) {
            break;
        }
        strcpy(candidate->keywords[i], token);
        i++;

        token = strtok(NULL, " ,\t\n");
    }
    candidate->num_keywords = i;
}

void read_file(char *filename, Candidate candidates[], int *num_candidates) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    int i = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        Candidate candidate;
        parse_line(line, &candidate);
        candidates[i] = candidate;
        i++;
    }
    *num_candidates = i;
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    Candidate candidates[100];
    int num_candidates;

    read_file(argv[1], candidates, &num_candidates);

    printf("Resume Parser Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("\nName: %s\n", candidates[i].name);
        printf("Keywords:\n");
        for (int j = 0; j < candidates[i].num_keywords; j++) {
            printf("%s\n", candidates[i].keywords[j]);
        }
    }

    return 0;
}