//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char skills[MAX_LENGTH];
} Resume;

// Function prototypes
void readResumes(Resume resumes[], int *count);
void displayResumes(const Resume resumes[], int count);
void extractFields(const char *line, Resume *resume);

int main() {
    Resume resumes[MAX_RESUMES];
    int count = 0;

    printf("Welcome to the Resume Parsing System!\n");
    
    readResumes(resumes, &count);
    
    if (count == 0) {
        printf("No resumes found! Please add some resumes to the input file.\n");
    } else {
        displayResumes(resumes, count);
    }

    printf("Thank you for using the Resume Parsing System! Goodbye!\n");
    return 0;
}

void readResumes(Resume resumes[], int *count) {
    FILE *file = fopen("resumes.txt", "r");
    if (!file) {
        perror("Could not open resumes.txt");
        return;
    }

    char line[MAX_LENGTH];
    Resume currentResume;
    *count = 0;

    while (fgets(line, sizeof(line), file)) {
        extractFields(line, &currentResume);
        resumes[(*count)++] = currentResume;
    }

    fclose(file);
}

void extractFields(const char *line, Resume *resume) {
    char *token;

    // Initialize resume
    strcpy(resume->name, "Unknown");
    strcpy(resume->email, "Unknown");
    strcpy(resume->skills, "None");

    // Extract name
    token = strtok(line, ","); // Assuming name is before first comma
    if (token) {
        strcpy(resume->name, token);
    }

    // Extract email
    token = strtok(NULL, ","); // Assuming email is next
    if (token) {
        strcpy(resume->email, token);
    }

    // Extract skills
    token = strtok(NULL, ","); // Assuming skills are last
    if (token) {
        strcpy(resume->skills, token);
    }
}

void displayResumes(const Resume resumes[], int count) {
    printf("\nHere are the parsed resumes:\n\n");
    
    for (int i = 0; i < count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name   : %s\n", resumes[i].name);
        printf("Email  : %s\n", resumes[i].email);
        printf("Skills : %s\n\n", resumes[i].skills);
    }
}