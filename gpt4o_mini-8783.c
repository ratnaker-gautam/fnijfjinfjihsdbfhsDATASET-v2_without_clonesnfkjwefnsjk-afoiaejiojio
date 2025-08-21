//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS_LENGTH 300
#define MAX_EDUCATION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
} Resume;

void parseResume(const char *line, Resume *resume) {
    char *token;
    char lineCopy[500];
    strcpy(lineCopy, line);

    token = strtok(lineCopy, "\n");
    if (token) strcpy(resume->name, token);

    token = strtok(NULL, "\n");
    if (token) strcpy(resume->email, token);

    token = strtok(NULL, "\n");
    if (token) strcpy(resume->skills, token);

    token = strtok(NULL, "\n");
    if (token) strcpy(resume->education, token);
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: %s\n", resume->skills);
    printf("Education: %s\n", resume->education);
    printf("--------------------------------\n");
}

void loadResumes(const char *filename, Resume resumes[], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[500];
    *count = 0;
    while (fgets(line, sizeof(line), file) && *count < MAX_RESUMES) {
        parseResume(line, &resumes[*count]);
        (*count)++;
    }

    fclose(file);
}

int main() {
    Resume resumes[MAX_RESUMES];
    int count;

    loadResumes("resumes.txt", resumes, &count);

    printf("Parsed Resumes:\n");
    printf("--------------------------------\n");
    for (int i = 0; i < count; i++) {
        printResume(&resumes[i]);
    }

    return 0;
}