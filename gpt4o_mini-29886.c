//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

Resume resumes[MAX_RESUMES];
int resume_count = 0;

void parseResume(const char *line) {
    if (resume_count >= MAX_RESUMES) {
        printf("Maximum resume limit reached.\n");
        return;
    }

    Resume new_resume;
    char *token;

    // Extract name
    token = strtok(line, ",");
    if (token != NULL) {
        strncpy(new_resume.name, token, MAX_NAME_LENGTH);
        new_resume.name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    }

    // Extract email
    token = strtok(NULL, ",");
    if (token != NULL) {
        strncpy(new_resume.email, token, MAX_EMAIL_LENGTH);
        new_resume.email[MAX_EMAIL_LENGTH - 1] = '\0';
    }

    // Extract phone
    token = strtok(NULL, ",");
    if (token != NULL) {
        strncpy(new_resume.phone, token, MAX_PHONE_LENGTH);
        new_resume.phone[MAX_PHONE_LENGTH - 1] = '\0';
    }

    // Extract skills
    token = strtok(NULL, ",");
    if (token != NULL) {
        strncpy(new_resume.skills, token, MAX_SKILLS_LENGTH);
        new_resume.skills[MAX_SKILLS_LENGTH - 1] = '\0';
    }

    resumes[resume_count++] = new_resume;
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("----------------------------------------------------\n");
}

void displayResumes() {
    printf("Parsed Resumes:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < resume_count; i++) {
        printResume(&resumes[i]);
    }
}

void readResumesFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';
        parseResume(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readResumesFromFile(argv[1]);
    displayResumes();

    return EXIT_SUCCESS;
}