//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[50];
    char email[60];
    char phone[15];
    char skills[5][30]; // Limiting to 5 skills
    int skill_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int reading_skills = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            reading_skills = 1;
            resume->skill_count = 0;
        } else if (reading_skills) {
            if (resume->skill_count < 5) {
                sscanf(line, "%[^\n]", resume->skills[resume->skill_count++]);
            }
        }
    }

    fclose(file);
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    // Sample resume filenames
    const char *files[] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt",
    };

    for (int i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
        if (resume_count < MAX_RESUMES) {
            parse_resume(files[i], &resumes[resume_count++]);
        } else {
            printf("Maximum resume limit reached.\n");
            break;
        }
    }

    printf("Parsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("\nResume %d:\n", i + 1);
        print_resume(&resumes[i]);
    }

    return 0;
}