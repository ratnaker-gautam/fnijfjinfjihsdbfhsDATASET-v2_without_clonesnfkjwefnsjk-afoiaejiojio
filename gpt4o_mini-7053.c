//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skill_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *token = strtok(line + 7, ",");
        resume->skill_count = 0;
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, " %[^ \n]", resume->skills[resume->skill_count++]);
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
    printf("\n");
}

int main(void) {
    FILE *file = fopen("resumes.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file 'resumes.txt'\n");
        return 1;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file) && resume_count < MAX_RESUMES) {
        Resume resume = {"", "", {""}, 0};
        do {
            if (line[0] != '\n') {
                parse_line(line, &resume);
            }
        } while (fgets(line, sizeof(line), file) && line[0] != '\n');

        resumes[resume_count++] = resume;
    }

    fclose(file);

    printf("Parsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return 0;
}