//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_FIELD_LENGTH 128

typedef struct {
    char name[MAX_FIELD_LENGTH];
    char email[MAX_FIELD_LENGTH];
    char phone[MAX_FIELD_LENGTH];
    char skills[MAX_FIELD_LENGTH * 10]; // Assume a candidate can have multiple skills
    char experience[MAX_FIELD_LENGTH * 10]; // Text field for work experience
} Resume;

// Function prototypes
void parseResume(const char *resumeText, Resume *resume);
void printResume(const Resume *resume);
void sanitizeInput(char *input, size_t length);

int main() {
    FILE *file;
    char *filename = "resumes.txt"; // Example filename
    Resume resumes[MAX_RESUMES];
    char line[MAX_LINE_LENGTH];
    int resumeCount = 0;

    file = fopen(filename, "r");
    if (!file) {
        perror("Error opening the resume file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file) && resumeCount < MAX_RESUMES) {
        sanitizeInput(line, sizeof(line));
        parseResume(line, &resumes[resumeCount]);
        resumeCount++;
    }

    fclose(file);

    for (int i = 0; i < resumeCount; i++) {
        printf("\nResume #%d:\n", i + 1);
        printResume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}

void parseResume(const char *resumeText, Resume *resume) {
    char *token;
    char buffer[MAX_LINE_LENGTH];

    // Assume that the format is: Name, Email, Phone, Skills, Experience
    strcpy(buffer, resumeText);
    
    // Extracting Name
    token = strtok(buffer, ",");
    if (token) {
        strncpy(resume->name, token, MAX_FIELD_LENGTH);
        resume->name[MAX_FIELD_LENGTH - 1] = '\0'; // Ensure null termination
    }

    // Extracting Email
    token = strtok(NULL, ",");
    if (token) {
        strncpy(resume->email, token, MAX_FIELD_LENGTH);
        resume->email[MAX_FIELD_LENGTH - 1] = '\0'; // Ensure null termination
    }

    // Extracting Phone
    token = strtok(NULL, ",");
    if (token) {
        strncpy(resume->phone, token, MAX_FIELD_LENGTH);
        resume->phone[MAX_FIELD_LENGTH - 1] = '\0'; // Ensure null termination
    }

    // Extracting Skills
    token = strtok(NULL, ",");
    if (token) {
        strncpy(resume->skills, token, MAX_FIELD_LENGTH * 10);
        resume->skills[MAX_FIELD_LENGTH * 10 - 1] = '\0'; // Ensure null termination
    }

    // Extracting Experience
    token = strtok(NULL, ",");
    if (token) {
        strncpy(resume->experience, token, MAX_FIELD_LENGTH * 10);
        resume->experience[MAX_FIELD_LENGTH * 10 - 1] = '\0'; // Ensure null termination
    }
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
}

void sanitizeInput(char *input, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if (input[i] == '\n') {
            input[i] = '\0'; // Replace newline with null character
            break;
        }
    }
    
    // Additional sanitation can be added as needed for security
}