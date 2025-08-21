//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char address[100];
    char education[1000];
    char skills[1000];
    char experience[1000];
} Resume;

bool parse_resume(Resume *resume, char *input) {
    int line_num = 0;
    char *token = strtok(input, "\n");
    while (token!= NULL) {
        if (strcmp(token, "NAME") == 0) {
            strcpy(resume->name, strtok(NULL, "\n"));
        } else if (strcmp(token, "EMAIL") == 0) {
            strcpy(resume->email, strtok(NULL, "\n"));
        } else if (strcmp(token, "PHONE") == 0) {
            strcpy(resume->phone, strtok(NULL, "\n"));
        } else if (strcmp(token, "ADDRESS") == 0) {
            strcpy(resume->address, strtok(NULL, "\n"));
        } else if (strcmp(token, "EDUCATION") == 0) {
            strcpy(resume->education, strtok(NULL, "\n"));
        } else if (strcmp(token, "SKILLS") == 0) {
            strcpy(resume->skills, strtok(NULL, "\n"));
        } else if (strcmp(token, "EXPERIENCE") == 0) {
            strcpy(resume->experience, strtok(NULL, "\n"));
        } else {
            // Invalid field, skip this line
            token = strtok(NULL, "\n");
            line_num++;
        }
        token = strtok(NULL, "\n");
    }
    return (line_num == 7);
}

int main() {
    Resume resume;
    char input[] = "NAME\nJohn Doe\nEMAIL\njdoe@example.com\nPHONE\n555-123-4567\nADDRESS\n123 Main St\nEDUCATION\nBachelor of Science in Computer Science, XYZ University, 2015\nSKILLS\nC++, Java, Python\nEXPERIENCE\nSoftware Engineer, ABC Corp, 2016-present";
    parse_resume(&resume, input);
    printf("Name: %s\nEmail: %s\nPhone: %s\nAddress: %s\nEducation: %s\nSkills: %s\nExperience: %s\n",
           resume.name, resume.email, resume.phone, resume.address, resume.education, resume.skills, resume.experience);
    return 0;
}