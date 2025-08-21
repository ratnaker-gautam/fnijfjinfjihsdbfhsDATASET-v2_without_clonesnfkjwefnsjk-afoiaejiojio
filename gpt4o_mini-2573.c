//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 1024
#define MAX_NAME_SIZE 100
#define MAX_EMAIL_SIZE 100
#define MAX_PHONE_SIZE 20
#define MAX_SKILLS_SIZE 5
#define MAX_SKILL_NAME_SIZE 30

typedef struct {
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
    char phone[MAX_PHONE_SIZE];
    char skills[MAX_SKILLS_SIZE][MAX_SKILL_NAME_SIZE];
} Resume;

void extract_information(const char *resume_text, Resume *resume) {
    char *line = strtok(resume_text, "\n");
    int skill_count = 0;

    while (line != NULL) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            char *skill = strtok(line + 7, ", "); // Skip "Skills:"
            while (skill != NULL && skill_count < MAX_SKILLS_SIZE) {
                strcpy(resume->skills[skill_count], skill);
                skill_count++;
                skill = strtok(NULL, ", ");
            }
        }
        line = strtok(NULL, "\n");
    }
}

void display_resume(const Resume *resume) {
    printf("\n---------- Parsed Resume ----------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < MAX_SKILLS_SIZE; i++) {
        if (strlen(resume->skills[i]) > 0) {
            printf("%s", resume->skills[i]);
            if (i < MAX_SKILLS_SIZE - 1 && strlen(resume->skills[i + 1]) > 0) {
                printf(", ");
            }
        }
    }
    printf("\n-----------------------------------\n");
}

int main() {
    printf("Welcome to the Resume Parsing System!\n");

    // Simulated resume input
    char resume_text[MAX_RESUME_SIZE] = "Name: John Doe\n"
                                          "Email: john.doe@example.com\n"
                                          "Phone: +1234567890\n"
                                          "Skills: C, C++, Python, SQL, Git";

    Resume resume;
    memset(&resume, 0, sizeof(resume)); // Initialize resume structure to zero

    extract_information(resume_text, &resume);
    display_resume(&resume);

    return 0;
}