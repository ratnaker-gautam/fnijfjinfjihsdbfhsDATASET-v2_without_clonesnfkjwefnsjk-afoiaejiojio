//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 2048
#define MAX_NAME_SIZE 100
#define MAX_EMAIL_SIZE 100
#define MAX_SKILLS_SIZE 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
    char skills[MAX_SKILLS_SIZE][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char* content, Resume* resume) {
    const char* name_start = strstr(content, "Name:");
    const char* email_start = strstr(content, "Email:");
    const char* skills_start = strstr(content, "Skills:");

    if (name_start) {
        name_start += 5; // Skip "Name: "
        sscanf(name_start, "%[^\n]", resume->name);
    } else {
        strcpy(resume->name, "N/A");
    }

    if (email_start) {
        email_start += 6; // Skip "Email: "
        sscanf(email_start, "%[^\n]", resume->email);
    } else {
        strcpy(resume->email, "N/A");
    }

    if (skills_start) {
        skills_start += 8; // Skip "Skills: "
        char* skill = strtok((char*)skills_start, ",");
        resume->skill_count = 0;

        while (skill && resume->skill_count < MAX_SKILLS_SIZE) {
            sscanf(skill, "%[^\n]", resume->skills[resume->skill_count]);
            skill = strtok(NULL, ",");
            resume->skill_count++;
        }
    } else {
        resume->skill_count = 0;
    }
}

void print_resume(const Resume* resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int main() {
    Resume resume;
    char* mock_resume_content = 
        "Name: John Doe\n"
        "Email: john.doe@example.com\n"
        "Skills: C Programming, Data Structures, Algorithms, Linux Basics, Teamwork\n";

    parse_resume(mock_resume_content, &resume);
    print_resume(&resume);

    return 0;
}