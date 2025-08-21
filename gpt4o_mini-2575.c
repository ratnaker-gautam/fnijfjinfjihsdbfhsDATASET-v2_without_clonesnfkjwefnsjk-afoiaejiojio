//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 2048
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_SKILL_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_NAME_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *resume_text, Resume *resume) {
    char *line = strtok(resume_text, "\n");
    int skill_index = 0;
    
    while(line != NULL) {
        if (strncmp(line, "Name: ", 6) == 0) {
            strncpy(resume->name, line + 6, MAX_NAME_LENGTH);
            resume->name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        } else if (strncmp(line, "Email: ", 7) == 0) {
            strncpy(resume->email, line + 7, MAX_EMAIL_LENGTH);
            resume->email[MAX_EMAIL_LENGTH - 1] = '\0';
        } else if (strncmp(line, "Phone: ", 7) == 0) {
            strncpy(resume->phone, line + 7, MAX_PHONE_LENGTH);
            resume->phone[MAX_PHONE_LENGTH - 1] = '\0';
        } else if (strncmp(line, "Skills: ", 8) == 0) {
            char *skill = strtok(line + 8, ", ");
            while(skill != NULL && skill_index < MAX_SKILLS) {
                strncpy(resume->skills[skill_index], skill, MAX_SKILL_NAME_LENGTH);
                resume->skills[skill_index][MAX_SKILL_NAME_LENGTH - 1] = '\0';
                skill_index++;
                skill = strtok(NULL, ", ");
            }
        }
        line = strtok(NULL, "\n");
    }
    resume->skill_count = skill_index;
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for(int i = 0; i < resume->skill_count; i++) {
        printf("%s%s", resume->skills[i], (i < resume->skill_count - 1) ? ", " : "\n");
    }
}

int main() {
    char resume_text[MAX_RESUME_LENGTH] = 
        "Name: John Doe\n"
        "Email: john.doe@example.com\n"
        "Phone: +1234567890\n"
        "Skills: C, C++, Python, Data Structures\n";

    Resume resume;
    memset(&resume, 0, sizeof(Resume)); // Initialize the resume struct to zero

    parse_resume(resume_text, &resume);
    
    print_resume(&resume);

    return 0;
}