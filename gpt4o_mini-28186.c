//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void init_resume(Resume* resume) {
    memset(resume->name, 0, MAX_NAME_LENGTH);
    memset(resume->email, 0, MAX_EMAIL_LENGTH);
    resume->skill_count = 0;
}

void parse_line(const char* line, Resume* resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char skill_list[MAX_LINE_LENGTH];
        sscanf(line + 7, "%[^\n]", skill_list);
        
        char* token = strtok(skill_list, ", ");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count++], token, MAX_SKILL_LENGTH);
            token = strtok(NULL, ", ");
        }
    }
}

void print_resume(const Resume* resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    FILE* file = fopen("resumes.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open resumes.txt\n");
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) && resume_count < MAX_RESUMES) {
        init_resume(&resumes[resume_count]);

        do {
            parse_line(line, &resumes[resume_count]);
            fgets(line, sizeof(line), file);
        } while (line[0] != '\n' && !feof(file));

        resume_count++;
    }

    fclose(file);

    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
        printf("\n");
    }

    return EXIT_SUCCESS;
}