//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 4096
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

void parse_resume(const char *resume_text, Resume *resume) {
    char *line = strtok(resume_text, "\n");
    
    // Parse Name
    if (line != NULL) {
        strncpy(resume->name, line, MAX_NAME_LENGTH);
    }

    // Parse Email
    line = strtok(NULL, "\n");
    if (line != NULL) {
        strncpy(resume->email, line, MAX_EMAIL_LENGTH);
    }

    // Parse Phone
    line = strtok(NULL, "\n");
    if (line != NULL) {
        strncpy(resume->phone, line, MAX_PHONE_LENGTH);
    }
    
    // Parse Skills
    resume->skill_count = 0;
    while ((line = strtok(NULL, "\n")) != NULL && resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], line, MAX_SKILL_LENGTH);
        resume->skill_count++;
    }
}

void display_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    char resume_text[MAX_RESUME_SIZE] = 
        "John Doe\n"
        "john.doe@email.com\n"
        "123-456-7890\n"
        "C Programming\n"
        "Data Structures\n"
        "Algorithms\n"
        "Machine Learning\n";

    Resume my_resume;
    parse_resume(resume_text, &my_resume);
    display_resume(&my_resume);

    return 0;
}