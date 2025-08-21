//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *line, Resume *resume) {
    char *token;
    int count = 0;

    // Tokenize name
    token = strtok(line, ",");
    if (token != NULL) {
        strncpy(resume->name, token, MAX_NAME_LENGTH);
        resume->name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
    }

    // Tokenize email
    token = strtok(NULL, ",");
    if (token != NULL) {
        strncpy(resume->email, token, MAX_EMAIL_LENGTH);
        resume->email[MAX_EMAIL_LENGTH - 1] = '\0'; // Ensure null-termination
    }

    // Tokenize skills
    while ((token = strtok(NULL, ",")) != NULL && count < MAX_SKILLS) {
        strncpy(resume->skills[count], token, MAX_SKILL_LENGTH);
        resume->skills[count][MAX_SKILL_LENGTH - 1] = '\0'; // Ensure null-termination
        count++;
    }
    resume->skill_count = count;
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("\n");
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    // Open the resume text file
    file = fopen("resumes.txt", "r");
    if (file == NULL) {
        perror("Unable to open file");
        return 1;
    }

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character from the end of the line
        line[strcspn(line, "\n")] = 0;

        // Parse the resume details from the line
        if (resume_count < MAX_RESUMES) {
            parse_resume(line, &resumes[resume_count]);
            resume_count++;
        } else {
            printf("Maximum resume limit reached.\n");
            break;
        }
    }

    // Close the file
    fclose(file);

    // Print all parsed resumes
    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return 0;
}