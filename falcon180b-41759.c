//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 256
#define MAX_SECTIONS 16

typedef struct {
    char *name;
    char *value;
} token_t;

typedef struct {
    char *section_name;
    int num_tokens;
    token_t tokens[MAX_TOKENS];
} section_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *section_name;
    int num_tokens;
    int i;
    section_t sections[MAX_SECTIONS];
    int num_sections;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    num_sections = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        section_name = strtok(NULL, ":");
        if (section_name == NULL) {
            continue;
        }

        num_tokens = 0;
        while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
            if (line[0] == ':') {
                break;
            }

            token = strtok(line, " \t\r\n");
            if (token == NULL) {
                break;
            }

            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens in section %s\n", section_name);
                exit(1);
            }

            sections[num_sections].section_name = strdup(section_name);
            sections[num_sections].num_tokens = num_tokens;
            for (i = 0; i < num_tokens; i++) {
                sections[num_sections].tokens[i].name = strdup(sections[num_sections].tokens[i - 1].name);
                sections[num_sections].tokens[i].value = strdup(token);
            }

            num_tokens++;
        }

        if (num_tokens == 0) {
            printf("Error: No tokens in section %s\n", section_name);
            exit(1);
        }

        num_sections++;
    }

    fclose(fp);

    for (i = 0; i < num_sections; i++) {
        printf("Section: %s\n", sections[i].section_name);
        for (int j = 0; j < sections[i].num_tokens; j++) {
            printf("\t%s = %s\n", sections[i].tokens[j].name, sections[i].tokens[j].value);
        }
        printf("\n");
    }

    return 0;
}