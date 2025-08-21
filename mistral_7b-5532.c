//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 100
#define MAX_SECTIONS 10
#define SECTION_SIZE 50

typedef struct {
    char name[MAX_NAME_LEN];
    char section[MAX_LINE_LEN][SECTION_SIZE];
    int section_count;
} Resume;

void parse_name(char *line, char *name) {
    int i = 0;
    while (line[i] != ':' && i < MAX_NAME_LEN - 1) {
        name[i] = toupper(line[i]);
        i++;
    }
    name[i] = '\0';
}

void parse_section(char *line, char (*sections)[MAX_LINE_LEN], int *count) {
    char section[SECTION_SIZE];
    int i = 0, j = 0;
    while (isspace(line[i]) && i < MAX_LINE_LEN) i++;
    while (line[i] != ':' && i < MAX_LINE_LEN) {
        section[j++] = line[i++];
        if (j >= SECTION_SIZE - 1) break;
    }
    section[j] = '\0';
    if (j > 0) {
        strcpy(sections[*count], section);
        (*count)++;
    }
}

void parse_line(char *line, Resume *resume) {
    char name[MAX_NAME_LEN];
    char sections[MAX_SECTIONS][MAX_LINE_LEN];
    int section_count = 0;
    parse_name(line, name);
    resume->section_count = section_count;
    if (strcmp(name, "NAME") != 0) {
        parse_section(line, sections, &section_count);
        for (int i = 0; i < resume->section_count; i++) {
            strcpy(resume->section[i], sections[i]);
        }
    }
}

int main() {
    char line[MAX_LINE_LEN];
    Resume resume;
    resume.section_count = 0;
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        parse_line(line, &resume);
        for (int i = 0; i < resume.section_count; i++) {
            printf("%s: %s\n", resume.section[i], resume.name);
        }
    }
    return 0;
}