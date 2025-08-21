//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 2048
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *resume_text, Resume *resume) {
    const char *name_start = strstr(resume_text, "Name: ");
    const char *email_start = strstr(resume_text, "Email: ");
    const char *skills_start = strstr(resume_text, "Skills: ");
    
    if (name_start != NULL) {
        name_start += strlen("Name: ");
        const char *name_end = strstr(name_start, "\n");
        int name_length = name_end ? name_end - name_start : MAX_NAME_LENGTH - 1;
        strncpy(resume->name, name_start, name_length);
        resume->name[name_length] = '\0'; // Null-terminate
    }

    if (email_start != NULL) {
        email_start += strlen("Email: ");
        const char *email_end = strstr(email_start, "\n");
        int email_length = email_end ? email_end - email_start : MAX_EMAIL_LENGTH - 1;
        strncpy(resume->email, email_start, email_length);
        resume->email[email_length] = '\0'; // Null-terminate
    }

    if (skills_start != NULL) {
        skills_start += strlen("Skills: ");
        char *skill_token = strtok((char *) skills_start, ",");
        resume->skill_count = 0;

        while (skill_token != NULL && resume->skill_count < MAX_SKILLS) {
            skill_token[strcspn(skill_token, "\n")] = '\0'; // Strip newline
            strncpy(resume->skills[resume->skill_count], skill_token, MAX_SKILL_LENGTH - 1);
            resume->skills[resume->skill_count][MAX_SKILL_LENGTH - 1] = '\0'; // Null-terminate
            resume->skill_count++;
            skill_token = strtok(NULL, ",");
        }
    }
}

void display_resume(const Resume *resume) {
    printf("------- Parsed Resume -------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n-----------------------------\n");
}

int main() {
    char resume_text[MAX_RESUME_SIZE] = 
        "Name: Adrian Wonder\n"
        "Email: adrian.wonder@example.com\n"
        "Skills: C, Linux, Parsing, AI, Networking\n";

    Resume parsed_resume;
    parse_resume(resume_text, &parsed_resume);
    
    display_resume(&parsed_resume);
    
    return 0;
}