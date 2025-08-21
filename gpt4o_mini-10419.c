//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUME_LENGTH 1024

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[5][30];
    int skill_count;
    char experience[20][MAX_LINE_LENGTH];
    int experience_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char *skill = strtok(line + 7, ",");
            resume->skill_count = 0;
            while (skill != NULL && resume->skill_count < 5) {
                sscanf(skill, "%[^\n]", resume->skills[resume->skill_count++]);
                skill = strtok(NULL, ",");
            }
        } else if (strncmp(line, "Experience:", 11) == 0) {
            char *exp = strtok(line + 11, ",");
            resume->experience_count = 0;
            while (exp != NULL && resume->experience_count < 20) {
                sscanf(exp, "%[^\n]", resume->experience[resume->experience_count++]);
                exp = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("\n----- Resume -----\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }

    printf("Experience:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        printf(" - %s\n", resume->experience[i]);
    }
    printf("------------------\n");
}

int main() {
    Resume resume;
    memset(&resume, 0, sizeof(resume));  // Initialize the resume structure

    const char *filename = "resume.txt";  // This should be a structured resume in text format
    parse_resume(filename, &resume);
    display_resume(&resume);

    return 0;
}