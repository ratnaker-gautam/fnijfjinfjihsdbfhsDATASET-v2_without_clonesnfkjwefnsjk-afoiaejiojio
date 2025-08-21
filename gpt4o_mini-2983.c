//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EXPERIENCES 5

typedef struct {
    char name[100];
    char email[100];
    char skills[MAX_SKILLS][50];
    char experiences[MAX_EXPERIENCES][150];
    int skill_count;
    int experience_count;
} Resume;

// Function to initialize the Resume structure
void initialize_resume(Resume *resume) {
    memset(resume->name, 0, sizeof(resume->name));
    memset(resume->email, 0, sizeof(resume->email));
    resume->skill_count = 0;
    resume->experience_count = 0;
}

// Function to parse the resume file
void parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file) != NULL) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Skills:") != NULL) {
            char *token = strtok(line + 7, ","); // Skip "Skills: "
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                strcpy(resume->skills[resume->skill_count++], token);
                token = strtok(NULL, ",");
            }
        } else if (strstr(line, "Experience:") != NULL) {
            char *token = strtok(line + 12, ","); // Skip "Experience: "
            while (token != NULL && resume->experience_count < MAX_EXPERIENCES) {
                strcpy(resume->experiences[resume->experience_count++], token);
                token = strtok(NULL, ",");
            }
        }
    }
}

// Function to display the parsed resume information
void display_resume(const Resume *resume) {
    printf("===================================\n");
    printf("              RESUME               \n");
    printf("===================================\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);

    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }

    printf("Experience:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        printf(" - %s\n", resume->experiences[i]);
    }
}

int main() {
    Resume my_resume;
    initialize_resume(&my_resume);

    const char *filename = "resume.txt"; // File containing the resume
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        fprintf(stderr, "Could not open the file %s for reading.\n", filename);
        return 1;
    }

    parse_resume(file, &my_resume);
    fclose(file);

    display_resume(&my_resume);

    return 0;
}