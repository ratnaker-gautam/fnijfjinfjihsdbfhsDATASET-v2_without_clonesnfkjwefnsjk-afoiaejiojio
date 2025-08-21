//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

// Function to parse a single line of the resume
void parse_line(char *line, Resume *resume) {
    // Remove trailing newline character
    line[strcspn(line, "\n")] = 0;

    if (strncmp(line, "Name: ", 6) == 0) {
        strncpy(resume->name, line + 6, MAX_NAME_LENGTH);
    } else if (strncmp(line, "Email: ", 7) == 0) {
        strncpy(resume->email, line + 7, MAX_EMAIL_LENGTH);
    } else if (strncmp(line, "Phone: ", 7) == 0) {
        strncpy(resume->phone, line + 7, MAX_PHONE_LENGTH);
    } else if (strncmp(line, "Skill: ", 7) == 0) {
        if (resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count], line + 7, MAX_SKILL_LENGTH);
            resume->skill_count++;
        } else {
            printf("Max skills reached in resume for %s\n", resume->name);
        }
    }
}

// Function to print the parsed resume details
void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
}

// Function to initialize resume
void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

// Main function to read and parse resume from a file
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    Resume resume;
    initialize_resume(&resume);
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }

    fclose(file);
    
    // Print parsed resume details
    print_resume(&resume);

    return EXIT_SUCCESS;
}