//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: configurable
// C Resume Parsing System
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FIELDS 10

typedef struct {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char address[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
    char skills[MAX_LINE_LENGTH];
    char summary[MAX_LINE_LENGTH];
} Resume;

void parse_resume(Resume *resume, char *input) {
    char *line = strtok(input, "\n");
    int i = 0;
    while (line != NULL && i < MAX_FIELDS) {
        if (strcmp(line, "Name:") == 0) {
            strcpy(resume->name, line);
        } else if (strcmp(line, "Email:") == 0) {
            strcpy(resume->email, line);
        } else if (strcmp(line, "Phone:") == 0) {
            strcpy(resume->phone, line);
        } else if (strcmp(line, "Address:") == 0) {
            strcpy(resume->address, line);
        } else if (strcmp(line, "Education:") == 0) {
            strcpy(resume->education, line);
        } else if (strcmp(line, "Experience:") == 0) {
            strcpy(resume->experience, line);
        } else if (strcmp(line, "Skills:") == 0) {
            strcpy(resume->skills, line);
        } else if (strcmp(line, "Summary:") == 0) {
            strcpy(resume->summary, line);
        }
        line = strtok(NULL, "\n");
        i++;
    }
}

int main() {
    Resume resume;
    char input[MAX_LINE_LENGTH];
    scanf("%[^\n]%*c", input);
    parse_resume(&resume, input);
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
    printf("Summary: %s\n", resume.summary);
    return 0;
}