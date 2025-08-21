//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct ResumeTag {
    char name[50];
    char value[100];
} ResumeTag;

void parseTag(char *tag, ResumeTag *resume) {
    int i = 0;
    char *start = tag;

    while (*tag != ':' && *tag != '\0') tag++;
    tag++;

    while (*tag != ':' && *tag != '\0') {
        resume->name[i++] = tolower(*tag);
        tag++;
    }
    resume->name[i] = '\0';

    i = 0;
    start = tag;

    while (*tag != ';' && *tag != '\0') {
        resume->value[i++] = *tag;
        tag++;
    }
    resume->value[i] = '\0';
}

int main() {
    FILE *resumeFile;
    char line[100];
    ResumeTag tag;

    resumeFile = fopen("resume.txt", "r");
    if (resumeFile == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), resumeFile) != NULL) {
        char *token = strtok(line, " ");
        if (token != NULL) {
            parseTag(token, &tag);
            printf("%s: %s\n", tag.name, tag.value);
        }
    }

    fclose(resumeFile);
    return 0;
}