//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_line(const char *line, Resume *resume);
void display_resume(const Resume *resume);
void init_resume(Resume *resume);
int is_empty_line(const char *line);
void add_skill(const char *skill, Resume *resume);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Resume resume;

    init_resume(&resume);

    file = fopen("resume.txt", "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        if (!is_empty_line(line)) {
            parse_line(line, &resume);
        }
    }

    fclose(file);

    display_resume(&resume);
    return EXIT_SUCCESS;
}

void init_resume(Resume *resume) {
    strcpy(resume->name, "");
    strcpy(resume->email, "");
    strcpy(resume->phone, "");
    resume->skill_count = 0;
}

int is_empty_line(const char *line) {
    return line[0] == '\n' || line[0] == '\r';
}

void parse_line(const char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, " %[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, " %[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, " %[^\n]", resume->phone);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *token = strtok(line + 7, ", ");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            add_skill(token, resume);
            token = strtok(NULL, ", ");
        }
    }
}

void add_skill(const char *skill, Resume *resume) {
    strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LENGTH - 1);
    resume->skills[resume->skill_count][MAX_SKILL_LENGTH - 1] = '\0'; // Ensure null-termination
    resume->skill_count++;
}

void display_resume(const Resume *resume) {
    printf("Resume:\n");
    printf("-------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");

    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }

    if (resume->skill_count == 0) {
        printf("No skills listed.\n");
    }
}