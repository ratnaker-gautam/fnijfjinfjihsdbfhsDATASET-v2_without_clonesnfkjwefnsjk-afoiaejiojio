//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 1024
#define MAX_SECTIONS 1024

typedef struct {
    char *name;
    char *value;
} Token;

typedef struct {
    char *name;
    int count;
} Section;

int parse_line(char *line, Token *tokens, int *num_tokens) {
    char *token = strtok(line, " ");
    while (token!= NULL) {
        if (*num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens in line.\n");
            exit(1);
        }
        tokens[*num_tokens].name = strdup(token);
        tokens[*num_tokens].value = NULL;
        (*num_tokens)++;
        token = strtok(NULL, " ");
    }
    return 0;
}

int parse_section(char *line, Section *sections, int *num_sections) {
    char *section_name = strtok(line, ":");
    if (section_name == NULL) {
        printf("Error: Invalid section name.\n");
        exit(1);
    }
    if (*num_sections >= MAX_SECTIONS) {
        printf("Error: Too many sections in resume.\n");
        exit(1);
    }
    sections[*num_sections].name = strdup(section_name);
    sections[*num_sections].count = 0;
    (*num_sections)++;
    return 0;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    Section sections[MAX_SECTIONS];
    int num_sections = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open resume file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (line[0] == '#') {
            parse_section(line, sections, &num_sections);
        } else {
            parse_line(line, tokens, &num_tokens);
        }
    }

    fclose(fp);

    // Print parsed tokens
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s = %s\n", i, tokens[i].name, tokens[i].value);
    }

    // Print section counts
    for (int i = 0; i < num_sections; i++) {
        printf("Section %s has %d tokens.\n", sections[i].name, sections[i].count);
    }

    return 0;
}