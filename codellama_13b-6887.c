//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_RESUME_LINES 100
#define MAX_RESUME_FIELDS 10

typedef struct {
    char name[MAX_LINE_LENGTH];
    char contact_info[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
    char skills[MAX_LINE_LENGTH];
} Resume;

void parse_resume(char *resume_text, Resume *resume) {
    char *line = strtok(resume_text, "\n");
    int line_number = 0;
    while (line != NULL) {
        if (line_number == 0) {
            strcpy(resume->name, line);
        } else if (line_number == 1) {
            strcpy(resume->contact_info, line);
        } else if (line_number == 2) {
            strcpy(resume->education, line);
        } else if (line_number == 3) {
            strcpy(resume->experience, line);
        } else if (line_number == 4) {
            strcpy(resume->skills, line);
        }
        line = strtok(NULL, "\n");
        line_number++;
    }
}

int main() {
    char resume_text[MAX_RESUME_LINES][MAX_LINE_LENGTH];
    Resume resume;
    int i;
    for (i = 0; i < MAX_RESUME_LINES; i++) {
        printf("Enter line %d of the resume: ", i + 1);
        fgets(resume_text[i], MAX_LINE_LENGTH, stdin);
    }
    parse_resume(resume_text, &resume);
    printf("Name: %s\n", resume.name);
    printf("Contact Info: %s\n", resume.contact_info);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
    return 0;
}