//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 128
#define MAX_EMAIL_LENGTH 128
#define MAX_PHONE_LENGTH 16
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_line(const char *line, Resume *resume) {
    // Parses specific lines into Resume structure
    if (strncmp(line, "Name:", 5) == 0) {
        strcpy(resume->name, line + 5);
        resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline character
    } else if (strncmp(line, "Email:", 6) == 0) {
        strcpy(resume->email, line + 6);
        resume->email[strcspn(resume->email, "\n")] = 0;
    } else if (strncmp(line, "Phone:", 6) == 0) {
        strcpy(resume->phone, line + 6);
        resume->phone[strcspn(resume->phone, "\n")] = 0;
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *token = strtok(line + 7, ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strcpy(resume->skills[resume->skill_count++], token);
            resume->skills[resume->skill_count - 1][strcspn(resume->skills[resume->skill_count - 1], "\n")] = 0;
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    // Prints the parsed resume information
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

void parse_resume_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    Resume resume;
    resume.skill_count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }

    fclose(file);
    print_resume(&resume);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_resume_file(argv[1]);
    return EXIT_SUCCESS;
}