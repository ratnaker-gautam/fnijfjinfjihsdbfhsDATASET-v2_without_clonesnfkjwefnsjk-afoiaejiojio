//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[100];
    char contact[100];
    char skills[512];
    char experience[512];
} Resume;

void parseResume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(resume->name, line + 5);
            resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline
        } else if (strncmp(line, "Contact:", 8) == 0) {
            strcpy(resume->contact, line + 8);
            resume->contact[strcspn(resume->contact, "\n")] = 0; // Remove newline
        } else if (strncmp(line, "Skills:", 7) == 0) {
            strcpy(resume->skills, line + 7);
            resume->skills[strcspn(resume->skills, "\n")] = 0; // Remove newline
        } else if (strncmp(line, "Experience:", 11) == 0) {
            strcpy(resume->experience, line + 11);
            resume->experience[strcspn(resume->experience, "\n")] = 0; // Remove newline
        }
    }
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Contact: %s\n", resume->contact);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    FILE *file;
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;
    
    printf("Welcome to the Great Resume Parsing Adventure!\n");
    printf("Input the filename of the resumes: ");
    
    char filename[100];
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline
    
    if ((file = fopen(filename, "r")) == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return 1;
    }
    
    while (resumeCount < MAX_RESUMES) {
        parseResume(file, &resumes[resumeCount]);
        if (feof(file)) break;
        resumeCount++;
    }

    fclose(file);
    
    printf("\nParsed Resumes:\n");
    for (int i = 0; i < resumeCount; ++i) {
        printf("\n--- Resume %d ---\n", i + 1);
        printResume(&resumes[i]);
    }

    return 0;
}