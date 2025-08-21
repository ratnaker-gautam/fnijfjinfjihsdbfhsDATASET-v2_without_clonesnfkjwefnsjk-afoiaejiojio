//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define MAX_SECTIONS 10

typedef struct {
    char name[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} Token;

typedef struct {
    char name[MAX_LINE_LENGTH];
    int num_tokens;
    Token tokens[MAX_TOKENS];
} Section;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int num_sections = 0;
    Section sections[MAX_SECTIONS];
    char *token_name;
    int token_index;

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token_index = 0;
        token_name = strtok(line, ":");
        while (token_name!= NULL) {
            if (num_sections >= MAX_SECTIONS) {
                printf("Error: too many sections.\n");
                return 1;
            }
            strcpy(sections[num_sections].name, token_name);
            sections[num_sections].num_tokens = 0;
            sections[num_sections].tokens[0].name[0] = '\0';
            sections[num_sections].tokens[0].value[0] = '\0';
            num_sections++;
            token_name = strtok(NULL, ":");
        }
        while ((token_name = strtok(NULL, ":"))!= NULL) {
            if (num_sections >= MAX_SECTIONS) {
                printf("Error: too many sections.\n");
                return 1;
            }
            strcpy(sections[num_sections].tokens[sections[num_sections].num_tokens].name, token_name);
            sections[num_sections].num_tokens++;
            num_sections++;
        }
    }

    fclose(fp);

    for (int i = 0; i < num_sections; i++) {
        printf("Section: %s\n", sections[i].name);
        for (int j = 0; j < sections[i].num_tokens; j++) {
            printf("\t%s: %s\n", sections[i].tokens[j].name, sections[i].tokens[j].value);
        }
    }

    return 0;
}