//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 64
#define MAX_COMPANY_LENGTH 128
#define MAX_POSITION_LENGTH 64
#define MAX_SKILLS_LENGTH 512

typedef struct {
    char name[MAX_NAME_LENGTH];
    char company[MAX_COMPANY_LENGTH];
    char position[MAX_POSITION_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

Resume parseResume(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    Resume resume;
    memset(&resume, 0, sizeof(Resume));

    char line[MAX_LINE_LENGTH];
    char* token;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Name") == 0) {
            strcpy(resume.name, strtok(NULL, ","));
        } else if (strcmp(token, "Company") == 0) {
            strcpy(resume.company, strtok(NULL, ","));
        } else if (strcmp(token, "Position") == 0) {
            strcpy(resume.position, strtok(NULL, ","));
        } else if (strcmp(token, "Skills") == 0) {
            strcpy(resume.skills, strtok(NULL, ","));
        }
    }

    fclose(fp);
    return resume;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Company: %s\n", resume.company);
    printf("Position: %s\n", resume.position);
    printf("Skills: %s\n", resume.skills);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    Resume resume = parseResume(argv[1]);
    printResume(resume);

    return 0;
}