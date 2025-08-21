//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_EDUCATION_LENGTH 100

// Structure to hold the parsed resume information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skills_count;
    char education[MAX_EDUCATION_LENGTH];
} Resume;

// Function to initialize a Resume structure
void initResume(Resume *resume) {
    strcpy(resume->name, "Unnamed");
    strcpy(resume->email, "No Email");
    strcpy(resume->phone, "No Phone");
    resume->skills_count = 0;
    strcpy(resume->education, "No Education");
}

// Function to parse a single resume line and populate the Resume structure
void parseLine(char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *token = strtok(line + 7, ",");
        while (token != NULL && resume->skills_count < MAX_SKILLS) {
            sscanf(token, "%[^\n]", resume->skills[resume->skills_count]);
            resume->skills_count++;
            token = strtok(NULL, ",");
        }
    } else if (strncmp(line, "Education:", 10) == 0) {
        sscanf(line + 10, "%[^\n]", resume->education);
    }
}

// Function to display the parsed resume information
void displayResume(const Resume *resume) {
    printf("\n*** Parsed Resume ***\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skills_count; ++i) {
        printf("  - %s\n", resume->skills[i]);
    }
    printf("Education: %s\n", resume->education);
    printf("*************************\n\n");
}

// Main function to read the resume from a file and parse it
int main() {
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        perror("Could not open file");
        return 1;
    }

    Resume resume;
    initResume(&resume);
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseLine(line, &resume);
    }
    
    fclose(file);
    
    displayResume(&resume);
    
    return 0;
}