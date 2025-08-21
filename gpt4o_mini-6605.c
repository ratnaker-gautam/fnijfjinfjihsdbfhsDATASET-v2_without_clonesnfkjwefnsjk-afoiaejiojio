//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 20
#define MAX_RESUMES 50

typedef struct {
    char name[50];
    char email[100];
    char phone[15];
    char skills[MAX_SKILLS][30];
    int skillCount;
} Resume;

void initResume(Resume *resume) {
    resume->skillCount = 0;
}

void parseResume(char *line, Resume *resume) {
    char *token = strtok(line, ":");
    if (strcmp(token, "Name") == 0) {
        token = strtok(NULL, "\n");
        strcpy(resume->name, token);
    } else if (strcmp(token, "Email") == 0) {
        token = strtok(NULL, "\n");
        strcpy(resume->email, token);
    } else if (strcmp(token, "Phone") == 0) {
        token = strtok(NULL, "\n");
        strcpy(resume->phone, token);
    } else if (strcmp(token, "Skills") == 0) {
        token = strtok(NULL, ",\n");
        while (token != NULL && resume->skillCount < MAX_SKILLS) {
            strcpy(resume->skills[resume->skillCount], token);
            resume->skillCount++;
            token = strtok(NULL, ",\n");
        }
    }
}

void loadResumes(const char *filename, Resume *resumes, int *resumeCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    initResume(&resumes[*resumeCount]);

    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) == 0 || line[0] == '\n') {
            (*resumeCount)++;
            initResume(&resumes[*resumeCount]);
            continue;
        }
        parseResume(line, &resumes[*resumeCount]);
    }
    
    fclose(file);
}

void printResume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skillCount; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skillCount - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void printAllResumes(Resume *resumes, int resumeCount) {
    for (int i = 0; i <= resumeCount; i++) {
        printf("\n--- Resume %d ---\n", i + 1);
        printResume(&resumes[i]);
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    const char *filename = "resumes.txt";
    loadResumes(filename, resumes, &resumeCount);

    printAllResumes(resumes, resumeCount);

    return 0;
}