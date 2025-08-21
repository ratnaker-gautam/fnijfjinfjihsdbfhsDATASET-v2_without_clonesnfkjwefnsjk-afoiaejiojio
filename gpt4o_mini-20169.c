//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            char* skill_token = strtok(line + 7, ",");
            resume->skill_count = 0;
            while (skill_token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(skill_token, "%[^\n]", resume->skills[resume->skill_count]);
                resume->skill_count++;
                skill_token = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume* resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file1> <resume_file2> ...\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    for (int i = 1; i < argc; i++) {
        if (resume_count >= MAX_RESUMES) {
            fprintf(stderr, "Maximum number of resumes reached: %d\n", MAX_RESUMES);
            break;
        }
        parse_resume(argv[i], &resumes[resume_count]);
        resume_count++;
    }

    for (int i = 0; i < resume_count; i++) {
        display_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}