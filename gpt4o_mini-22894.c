//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100

typedef struct {
    char name[50];
    char education[100];
    char experience[100];
    char skills[100];
} Resume;

void parseResume(FILE *file, Resume *resume);
void displayResume(const Resume *resume);
int isEmptyLine(const char *line);
int isResumeEnd(const char *line);

void parseResume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    memset(resume, 0, sizeof(Resume)); // Clear the resume structure

    while (fgets(line, sizeof(line), file)) {
        if (isEmptyLine(line)) {
            continue; // Skip empty lines
        }

        if (isResumeEnd(line)) {
            break; // End of the current resume
        }
        
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(resume->name, line + 5, sizeof(resume->name) - 1);
            resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline character
        } else if (strncmp(line, "Education:", 10) == 0) {
            strncpy(resume->education, line + 10, sizeof(resume->education) - 1);
            resume->education[strcspn(resume->education, "\n")] = 0;
        } else if (strncmp(line, "Experience:", 11) == 0) {
            strncpy(resume->experience, line + 11, sizeof(resume->experience) - 1);
            resume->experience[strcspn(resume->experience, "\n")] = 0;
        } else if (strncmp(line, "Skills:", 7) == 0) {
            strncpy(resume->skills, line + 7, sizeof(resume->skills) - 1);
            resume->skills[strcspn(resume->skills, "\n")] = 0;
        }
    }
}

void displayResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("Skills: %s\n\n", resume->skills);
}

int isEmptyLine(const char *line) {
    return strlen(line) == 0 || (line[0] == '\n');
}

int isResumeEnd(const char *line) {
    return strncmp(line, "END_RESUME", 10) == 0;
}

int main() {
    FILE *file = fopen("resumes.txt", "r");
    if (!file) {
        fprintf(stderr, "Error opening file.\n");
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    while (resumeCount < MAX_RESUMES) {
        parseResume(file, &resumes[resumeCount]);
        if (strlen(resumes[resumeCount].name) == 0) {
            break; // No more resumes found
        }
        resumeCount++;
    }

    fclose(file);

    for (int i = 0; i < resumeCount; i++) {
        displayResume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}