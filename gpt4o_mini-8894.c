//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LENGTH 2048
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

void trim_newline(char *str) {
    char *p = strchr(str, '\n');
    if (p) *p = '\0';
}

void parse_name(const char *line, Resume *resume) {
    strncpy(resume->name, line, MAX_NAME_LENGTH);
    trim_newline(resume->name);
}

void parse_email(const char *line, Resume *resume) {
    strncpy(resume->email, line, MAX_EMAIL_LENGTH);
    trim_newline(resume->email);
}

void parse_phone(const char *line, Resume *resume) {
    strncpy(resume->phone, line, MAX_PHONE_LENGTH);
    trim_newline(resume->phone);
}

void parse_skills(const char *line, Resume *resume) {
    char *token;
    char *line_copy = strdup(line);
    token = strtok(line_copy, ",");
    while (token != NULL && resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], token, MAX_SKILL_LENGTH);
        trim_newline(resume->skills[resume->skill_count]);
        resume->skill_count++;
        token = strtok(NULL, ",");
    }
    free(line_copy);
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void parse_resume(const char *resume_text, Resume *resume) {
    char lines[MAX_RESUME_LENGTH][MAX_RESUME_LENGTH];
    int line_count = 0;

    char *token = strtok(resume_text, "\n");
    while (token != NULL && line_count < MAX_RESUME_LENGTH) {
        strncpy(lines[line_count], token, MAX_RESUME_LENGTH);
        line_count++;
        token = strtok(NULL, "\n");
    }

    if (line_count > 0) parse_name(lines[0], resume);
    if (line_count > 1) parse_email(lines[1], resume);
    if (line_count > 2) parse_phone(lines[2], resume);
    if (line_count > 3) {
        resume->skill_count = 0;
        for (int i = 3; i < line_count; i++) {
            parse_skills(lines[i], resume);
        }
    }
}

int main() {
    Resume resume;
    char resume_text[MAX_RESUME_LENGTH] = 
        "John Doe\n"
        "john.doe@example.com\n"
        "123-456-7890\n"
        "C, C++, Python, JavaScript\n"
        "HTML, CSS, SQL\n";

    memset(&resume, 0, sizeof(resume)); // Initialize resume
    parse_resume(resume_text, &resume);
    print_resume(&resume);

    return 0;
}