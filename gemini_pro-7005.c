//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

typedef struct {
    char *name;
    char *email;
    char *phone;
    char *skills[10];
    int num_skills;
} resume_t;

int main() {
    // Open the resume file
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return EXIT_FAILURE;
    }

    // Read the resume into a buffer
    char buffer[MAX_LINES][MAX_LINE_LENGTH];
    int num_lines = 0;
    while (fgets(buffer[num_lines], MAX_LINE_LENGTH, fp) != NULL) {
        num_lines++;
    }

    // Close the resume file
    fclose(fp);

    // Parse the resume
    resume_t resume;
    resume.name = NULL;
    resume.email = NULL;
    resume.phone = NULL;
    resume.num_skills = 0;

    for (int i = 0; i < num_lines; i++) {
        // Parse the line
        char *line = buffer[i];
        char *key = strtok(line, ":");
        char *value = strtok(NULL, "\n");

        // Update the resume
        if (strcmp(key, "Name") == 0) {
            resume.name = strdup(value);
        } else if (strcmp(key, "Email") == 0) {
            resume.email = strdup(value);
        } else if (strcmp(key, "Phone") == 0) {
            resume.phone = strdup(value);
        } else if (strcmp(key, "Skills") == 0) {
            char *skill = strtok(value, ",");
            while (skill != NULL) {
                resume.skills[resume.num_skills++] = strdup(skill);
                skill = strtok(NULL, ",");
            }
        }
    }

    // Print the resume
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Skills:\n");
    for (int i = 0; i < resume.num_skills; i++) {
        printf("  - %s\n", resume.skills[i]);
    }

    // Free the resume
    free(resume.name);
    free(resume.email);
    free(resume.phone);
    for (int i = 0; i < resume.num_skills; i++) {
        free(resume.skills[i]);
    }

    return EXIT_SUCCESS;
}