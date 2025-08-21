//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_CV_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
} Resume;

void parseResume(const char *cvContent, Resume *resume) {
    const char *nameToken = "Name: ";
    const char *emailToken = "Email: ";
    const char *phoneToken = "Phone: ";
    const char *skillsToken = "Skills: ";
    
    char *line = strtok(cvContent, "\n");
    
    while (line != NULL) {
        if (strncmp(line, nameToken, strlen(nameToken)) == 0) {
            strcpy(resume->name, line + strlen(nameToken));
        } else if (strncmp(line, emailToken, strlen(emailToken)) == 0) {
            strcpy(resume->email, line + strlen(emailToken));
        } else if (strncmp(line, phoneToken, strlen(phoneToken)) == 0) {
            strcpy(resume->phone, line + strlen(phoneToken));
        } else if (strncmp(line, skillsToken, strlen(skillsToken)) == 0) {
            char *token = strtok(line + strlen(skillsToken), ",");
            resume->skill_count = 0;
            while (token != NULL) {
                strcpy(resume->skills[resume->skill_count], token);
                resume->skill_count++;
                token = strtok(NULL, ",");
            }
        }
        line = strtok(NULL, "\n");
    }
}

void displayResume(const Resume *resume) {
    printf("---- Resume ----\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    char cvContent[MAX_CV_LENGTH] = 
        "Name: John Doe\n"
        "Email: john.doe@example.com\n"
        "Phone: 123-456-7890\n"
        "Skills: C, C++, Python, Java, SQL\n";

    Resume myResume;
    myResume.skill_count = 0;

    parseResume(cvContent, &myResume);
    displayResume(&myResume);

    return 0;
}