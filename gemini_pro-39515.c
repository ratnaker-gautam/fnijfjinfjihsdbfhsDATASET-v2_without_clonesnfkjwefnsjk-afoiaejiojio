//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char *name;
    char *email;
    char *phone;
    char *skills[10];
} Resume;

int main() {
    // Open the resume file
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the resume into an array of strings
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int num_lines = 0;
    while (fgets(lines[num_lines], MAX_LINE_LENGTH, file) != NULL) {
        num_lines++;
    }

    // Close the resume file
    fclose(file);

    // Parse the resume
    Resume resume;
    resume.name = NULL;
    resume.email = NULL;
    resume.phone = NULL;
    for (int i = 0; i < 10; i++) {
        resume.skills[i] = NULL;
    }

    for (int i = 0; i < num_lines; i++) {
        // Get the line type
        char *line = lines[i];
        char *type = strtok(line, ":");

        // Parse the line based on the type
        if (strcmp(type, "Name") == 0) {
            resume.name = strtok(NULL, "\n");
        } else if (strcmp(type, "Email") == 0) {
            resume.email = strtok(NULL, "\n");
        } else if (strcmp(type, "Phone") == 0) {
            resume.phone = strtok(NULL, "\n");
        } else if (strcmp(type, "Skills") == 0) {
            char *skill = strtok(NULL, ",");
            for (int j = 0; j < 10; j++) {
                if (resume.skills[j] == NULL) {
                    resume.skills[j] = skill;
                    break;
                }
            }
        }
    }

    // Print the resume
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Skills: ");
    for (int i = 0; i < 10; i++) {
        if (resume.skills[i] != NULL) {
            printf("%s, ", resume.skills[i]);
        }
    }
    printf("\n");

    // Free the memory allocated for the resume
    free(resume.name);
    free(resume.email);
    free(resume.phone);
    for (int i = 0; i < 10; i++) {
        free(resume.skills[i]);
    }

    return EXIT_SUCCESS;
}