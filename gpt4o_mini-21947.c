//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *filename, Resume *resume);
void display_resume(const Resume *resume);
void trim_newline(char *str);
int extract_skills(const char *line, Resume *resume);

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;
    char filename[MAX_LENGTH];

    while (resume_count < MAX_RESUMES) {
        printf("Enter the resume filename (or 'exit' to finish): ");
        fgets(filename, MAX_LENGTH, stdin);
        trim_newline(filename);

        if (strcmp(filename, "exit") == 0) {
            break;
        }

        parse_resume(filename, &resumes[resume_count]);
        display_resume(&resumes[resume_count]);
        resume_count++;
    }

    return 0;
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        
        if (strncmp(line, "Name: ", 6) == 0) {
            strcpy(resume->name, line + 6);
        } else if (strncmp(line, "Email: ", 7) == 0) {
            strcpy(resume->email, line + 7);
        } else if (strncmp(line, "Phone: ", 7) == 0) {
            strcpy(resume->phone, line + 7);
        } else if (strncmp(line, "Skills: ", 8) == 0) {
            resume->skill_count = extract_skills(line + 8, resume);
        }
    }

    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("\n--- Parsed Resume ---\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
    printf("---------------------\n");
}

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int extract_skills(const char *line, Resume *resume) {
    char *token;
    char *skills_line = strdup(line);
    int count = 0;

    token = strtok(skills_line, ",");
    while (token != NULL && count < MAX_SKILLS) {
        trim_newline(token);
        strcpy(resume->skills[count], token);
        count++;
        token = strtok(NULL, ",");
    }

    free(skills_line);
    return count;
}