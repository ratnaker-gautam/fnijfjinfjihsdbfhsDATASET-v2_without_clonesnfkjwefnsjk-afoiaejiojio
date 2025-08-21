//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
    char skills[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
} Resume;

int main() {
    Resume resume;
    char line[MAX_LINE_LENGTH];
    int i, j;

    // Initialize the resume structure
    memset(&resume, 0, sizeof(Resume));

    // Read the resume from the user
    printf("Enter the resume:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            break;
        }
        if (isalpha(line[0])) {
            // Name
            if (strstr(line, "Name") != NULL) {
                strcpy(resume.name, line);
            }
            // Experience
            else if (strstr(line, "Experience") != NULL) {
                strcpy(resume.experience, line);
            }
            // Skills
            else if (strstr(line, "Skills") != NULL) {
                strcpy(resume.skills, line);
            }
            // Education
            else if (strstr(line, "Education") != NULL) {
                strcpy(resume.education, line);
            }
        }
    }

    // Print the resume
    printf("Name: %s\n", resume.name);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
    printf("Education: %s\n", resume.education);

    return 0;
}