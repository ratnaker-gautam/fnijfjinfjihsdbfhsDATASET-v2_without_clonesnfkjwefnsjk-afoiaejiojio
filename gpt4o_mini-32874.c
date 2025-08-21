//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 1024

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[200];
} Resume;

void parseResume(char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            strcpy(resume->name, line + 5);
            resume->name[strcspn(resume->name, "\n")] = 0; // remove newline
        } else if (strstr(line, "Email:")) {
            strcpy(resume->email, line + 6);
            resume->email[strcspn(resume->email, "\n")] = 0; // remove newline
        } else if (strstr(line, "Phone:")) {
            strcpy(resume->phone, line + 6);
            resume->phone[strcspn(resume->phone, "\n")] = 0; // remove newline
        } else if (strstr(line, "Skills:")) {
            strcpy(resume->skills, line + 7);
            resume->skills[strcspn(resume->skills, "\n")] = 0; // remove newline
        }
    }

    fclose(file);
}

void printResume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("----------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume1.txt> <resume2.txt> ... <resumeN.txt>\n", argv[0]);
        return 1;
    }

    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    for (int i = 1; i < argc; i++) {
        if (resumeCount < MAX_RESUMES) {
            parseResume(argv[i], &resumes[resumeCount]);
            resumeCount++;
        } else {
            fprintf(stderr, "Maximum number of resumes reached.\n");
            break;
        }
    }

    printf("Parsed Resumes:\n");
    for (int i = 0; i < resumeCount; i++) {
        printResume(&resumes[i]);
    }

    return 0;
}