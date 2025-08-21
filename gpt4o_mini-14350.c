//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define NAME_LENGTH 100
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 15
#define SKILL_LENGTH 50
#define MAX_SKILLS 10

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char phone[PHONE_LENGTH];
    char skills[MAX_SKILLS][SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            resume->skill_count = 0;
            char *token = strtok(line + 7, ", ");
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                strcpy(resume->skills[resume->skill_count], token);
                resume->skill_count++;
                token = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    // Example resumes to parse
    // Ensure to create a file named 'resume1.txt' and 'resume2.txt' with the proper format
    const char *files[] = {"resume1.txt", "resume2.txt"};
    
    for (int i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
        parse_resume(files[i], &resumes[resume_count]);
        resume_count++;
    }

    for (int i = 0; i < resume_count; i++) {
        display_resume(&resumes[i]);
        printf("--------------------\n");
    }

    return 0;
}