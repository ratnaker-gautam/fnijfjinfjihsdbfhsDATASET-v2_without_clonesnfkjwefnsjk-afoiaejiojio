//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct ResumeLine_t {
    char *text;
    struct ResumeLine_t *next;
} ResumeLine;

typedef struct ResumeSection_t {
    char *title;
    ResumeLine *lines;
    struct ResumeSection_t *next;
} ResumeSection;

ResumeSection *parseSection(char *line) {
    ResumeSection *section = malloc(sizeof(ResumeSection));
    section->title = strtok(line, ":");
    section->title[strcspn(section->title, "\n")] = '\0';
    section->lines = NULL;
    char *token = NULL;
    while ((token = strtok(NULL, "\n")) != NULL) {
        ResumeLine *lineEntry = malloc(sizeof(ResumeLine));
        lineEntry->text = strdup(token);
        lineEntry->next = section->lines;
        section->lines = lineEntry;
    }
    section->next = NULL;
    return section;
}

void parseResume(char *resumeText) {
    char *line = strtok(resumeText, "\n");
    ResumeSection *currentSection = NULL;
    while (line != NULL) {
        if (strlen(line) > 0 && line[0] != '#') {
            if (currentSection == NULL) {
                currentSection = parseSection(line);
                if (currentSection == NULL) {
                    fprintf(stderr, "Failed to parse section title: %s\n", line);
                    return;
                }
                printf("== %s ==\n", currentSection->title);
            } else {
                ResumeLine *lineEntry = malloc(sizeof(ResumeLine));
                lineEntry->text = strdup(line);
                lineEntry->next = currentSection->lines;
                currentSection->lines = lineEntry;
            }
        } else {
            currentSection = NULL;
        }
        line = strtok(NULL, "\n");
    }
}

int main() {
    FILE *resumeFile = fopen("resume.txt", "r");
    if (resumeFile == NULL) {
        fprintf(stderr, "Could not open resume file.\n");
        return 1;
    }
    char resumeText[1024];
    size_t bytesRead = fread(resumeText, sizeof(char), sizeof(resumeText) - 1, resumeFile);
    resumeText[bytesRead] = '\0';
    fclose(resumeFile);
    parseResume(resumeText);
    return 0;
}