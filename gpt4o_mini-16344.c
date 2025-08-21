//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50
#define BUFFER_SIZE 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strncmp(buffer, "Name: ", 6) == 0) {
            strncpy(resume->name, buffer + 6, MAX_NAME_LENGTH - 1);
            resume->name[strcspn(resume->name, "\n")] = 0; // Strip newline
        } else if (strncmp(buffer, "Email: ", 7) == 0) {
            strncpy(resume->email, buffer + 7, MAX_EMAIL_LENGTH - 1);
            resume->email[strcspn(resume->email, "\n")] = 0; // Strip newline
        } else if (strncmp(buffer, "Skills: ", 8) == 0) {
            char* skill = strtok(buffer + 8, ", ");
            resume->skill_count = 0;
            while (skill != NULL && resume->skill_count < MAX_SKILLS) {
                strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LENGTH - 1);
                resume->skills[resume->skill_count][strcspn(resume->skills[resume->skill_count], "\n")] = 0; // Strip newline
                resume->skill_count++;
                skill = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
}

void print_resume(const Resume* resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
}

int main() {
    Resume resume = {0};

    const char* filename = "resume.txt";
    parse_resume(filename, &resume);

    print_resume(&resume);

    return 0;
}