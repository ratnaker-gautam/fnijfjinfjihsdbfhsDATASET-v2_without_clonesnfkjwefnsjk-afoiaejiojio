//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LEN 2048
#define MAX_NAME_LEN 256
#define MAX_EMAIL_LEN 256
#define MAX_SKILLS_LEN 512

typedef struct Resume {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char skills[MAX_SKILLS_LEN];
} Resume;

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_RESUME_LEN];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(resume->name, line + 5, MAX_NAME_LEN);
            resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline
        } else if (strncmp(line, "Email:", 6) == 0) {
            strncpy(resume->email, line + 6, MAX_EMAIL_LEN);
            resume->email[strcspn(resume->email, "\n")] = 0; // Remove newline
        } else if (strncmp(line, "Skills:", 7) == 0) {
            strncpy(resume->skills, line + 7, MAX_SKILLS_LEN);
            resume->skills[strcspn(resume->skills, "\n")] = 0; // Remove newline
        }
    }

    fclose(file);
}

void printResume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: %s\n", resume->skills);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume)); // Initialize resume struct

    parseResume(argv[1], &resume);
    printResume(&resume);

    return EXIT_SUCCESS;
}