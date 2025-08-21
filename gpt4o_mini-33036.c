//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1024
#define MAX_SKILLS 10
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_RESUME_LENGTH];
    int parsing_skills = 0;

    while (fgets(line, sizeof(line), file)) {
        // Removing trailing newline character
        line[strcspn(line, "\n")] = 0;

        // Check for name
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(resume->name, line + 5, MAX_NAME_LENGTH);
        }
        // Check for email
        else if (strncmp(line, "Email:", 6) == 0) {
            strncpy(resume->email, line + 6, MAX_EMAIL_LENGTH);
        }
        // Check for skills
        else if (strncmp(line, "Skills:", 7) == 0) {
            parsing_skills = 1;
        }
        // If skills started, read the skills
        else if (parsing_skills) {
            if (resume->skill_count < MAX_SKILLS) {
                strncpy(resume->skills[resume->skill_count], line, MAX_NAME_LENGTH);
                resume->skill_count++;
            }
        }
    }
    fclose(file);
}

void print_resume(const Resume *resume) {
    printf("Parsed Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume)); // Initialize to zero

    parse_resume(argv[1], &resume);
    print_resume(&resume);

    return EXIT_SUCCESS;
}