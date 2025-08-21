//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skill_count;
} Resume;

void parseResume(const char *filename, Resume *resumes, int *resume_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int current_resume = -1;
    
    while (fgets(line, sizeof(line), file)) {
        // Clean newline character
        line[strcspn(line, "\n")] = 0;

        if (strlen(line) == 0) continue; // Skip empty lines
        
        if (strncmp(line, "Name:", 5) == 0) {
            current_resume++;
            if (current_resume >= MAX_RESUMES) {
                fprintf(stderr, "Max resumes limit reached.\n");
                break;
            }
            strcpy(resumes[current_resume].name, line + 5);
            resumes[current_resume].skill_count = 0;
        } else if (strncmp(line, "Email:", 6) == 0) {
            if (current_resume >= 0) {
                strcpy(resumes[current_resume].email, line + 6);
            }
        } else if (strncmp(line, "Phone:", 6) == 0) {
            if (current_resume >= 0) {
                strcpy(resumes[current_resume].phone, line + 6);
            }
        } else if (strncmp(line, "Skills:", 7) == 0) {
            if (current_resume >= 0) {
                char *skill = strtok(line + 7, ",");
                while (skill && resumes[current_resume].skill_count < MAX_SKILLS) {
                    strcpy(resumes[current_resume].skills[resumes[current_resume].skill_count], skill);
                    resumes[current_resume].skill_count++;
                    skill = strtok(NULL, ",");
                }
            }
        }
    }
    *resume_count = current_resume + 1;
    fclose(file);
}

void displayResumes(const Resume *resumes, int resume_count) {
    printf("\nParsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("Resume #%d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Skills: ");
        for (int j = 0; j < resumes[i].skill_count; j++) {
            printf("%s", resumes[i].skills[j]);
            if (j < resumes[i].skill_count - 1) printf(", ");
        }
        printf("\n\n");
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    parseResume(argv[1], resumes, &resume_count);
    displayResumes(resumes, resume_count);

    return EXIT_SUCCESS;
}