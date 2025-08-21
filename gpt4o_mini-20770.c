//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS_LENGTH 500

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

int resumeCount = 0;
Resume resumes[MAX_RESUMES];

void parseResume(const char *resumeData) {
    Resume newResume;
    char *line, *temp;

    // Copy data into temp to avoid modifying original
    temp = strdup(resumeData);
    
    line = strtok(temp, "\n");
    if (line != NULL) {
        strncpy(newResume.name, line, MAX_NAME_LENGTH);
    }

    line = strtok(NULL, "\n");
    if (line != NULL) {
        strncpy(newResume.email, line, MAX_EMAIL_LENGTH);
    }

    line = strtok(NULL, "\n");
    if (line != NULL) {
        strncpy(newResume.skills, line, MAX_SKILLS_LENGTH);
    }

    // Store the parsed resume
    resumes[resumeCount++] = newResume;
    free(temp);
}

void displayResumes() {
    for (int i = 0; i < resumeCount; i++) {
        printf("Resume #%d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Skills: %s\n\n", resumes[i].skills);
    }
}

void clearResumes() {
    resumeCount = 0;
    printf("All resumes have been cleared.\n");
}

void saveToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    for (int i = 0; i < resumeCount; i++) {
        fprintf(file, "Resume #%d:\n", i + 1);
        fprintf(file, "Name: %s\n", resumes[i].name);
        fprintf(file, "Email: %s\n", resumes[i].email);
        fprintf(file, "Skills: %s\n\n", resumes[i].skills);
    }

    fclose(file);
    printf("Resumes saved to %s successfully.\n", filename);
}

int main() {
    char input[512];
    
    while (1) {
        printf("Enter resume data (3 lines: Name, Email, Skills) or 'exit' to quit:\n");
        printf("Input:\n");
        
        for (int i = 0; i < 3; i++) {
            if (fgets(input, sizeof(input), stdin) == NULL) {
                break;
            }
            if (strcmp(input, "exit\n") == 0) {
                exit(0);
            }
            parseResume(input);
        }

        displayResumes();
        
        char choice[10];
        printf("Do you want to save resumes to a file? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        if (strcmp(choice, "yes\n") == 0) {
            char filename[100];
            printf("Enter filename to save resumes: ");
            fgets(filename, sizeof(filename), stdin);
            filename[strcspn(filename, "\n")] = 0;  // Remove new line character
            saveToFile(filename);
        }

        printf("Do you want to clear all resumes? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        if (strcmp(choice, "yes\n") == 0) {
            clearResumes();
        }
    }

    return 0;
}