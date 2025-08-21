//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 512
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char skills[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
} Resume;

void parseResume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->phone);
        } else if (strncmp(line, "Education:", 10) == 0) {
            sscanf(line + 10, "%[^\n]", resume->education);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            sscanf(line + 7, "%[^\n]", resume->skills);
        } else if (strncmp(line, "Experience:", 11) == 0) {
            sscanf(line + 11, "%[^\n]", resume->experience);
        }
    }

    fclose(file);
}

void displayResume(const Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    char command[MAX_LINE_LENGTH];
    printf("Welcome to the Resume Parsing System!\n");
    printf("Please enter the filename to parse (or 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Resume Parsing System. Goodbye!\n");
            break;
        }

        if (resumeCount >= MAX_RESUMES) {
            printf("Maximum number of resumes reached.\n");
            continue;
        }

        parseResume(command, &resumes[resumeCount]);
        resumeCount++;

        printf("Resume parsed successfully! Here are the details:\n");
        displayResume(&resumes[resumeCount - 1]);
    }

    return 0;
}