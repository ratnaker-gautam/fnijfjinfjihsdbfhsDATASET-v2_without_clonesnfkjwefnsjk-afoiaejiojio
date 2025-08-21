//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char name[100];
    int age;
    char job[100];
    int experience;
    char skills[100][100];
    char education[100];
    char references[100];
} resume;

resume parse_resume(const char* resume_str) {
    resume r;
    char* ptr = strtok(resume_str, "\n");

    while (ptr!= NULL) {
        if (strncmp(ptr, "NAME:", 5) == 0) {
            strncpy(r.name, ptr + 5, 100);
        } else if (strncmp(ptr, "AGE:", 4) == 0) {
            sscanf(ptr + 4, "%d", &r.age);
        } else if (strncmp(ptr, "JOB:", 4) == 0) {
            strncpy(r.job, ptr + 4, 100);
        } else if (strncmp(ptr, "EXPERIENCE:", 13) == 0) {
            sscanf(ptr + 13, "%d", &r.experience);
        } else if (strncmp(ptr, "SKILLS:", 7) == 0) {
            strncpy(r.skills[r.experience], ptr + 7, 100);
        } else if (strncmp(ptr, "EDUCATION:", 10) == 0) {
            strncpy(r.education, ptr + 10, 100);
        } else if (strncmp(ptr, "REFERENCES:", 11) == 0) {
            strncpy(r.references, ptr + 11, 100);
        } else {
            ptr = strtok(NULL, "\n");
        }
        ptr = strtok(NULL, "\n");
    }

    return r;
}

int main() {
    const char* resume_str = "NAME: John Doe\nAGE: 25\nJOB: Software Engineer\nEXPERIENCE: 5\nSKILLS: C, Python, Java\nEDUCATION: Bachelor of Science in Computer Science\nREFERENCES: Jane Smith, 555-1234";

    resume r = parse_resume(resume_str);

    printf("Name: %s\n", r.name);
    printf("Age: %d\n", r.age);
    printf("Job: %s\n", r.job);
    printf("Experience: %d\n", r.experience);
    printf("Skills: ");
    for (int i = 0; i < r.experience; i++) {
        printf("%s ", r.skills[i]);
    }
    printf("\nEducation: %s\n", r.education);
    printf("References: %s\n", r.references);

    return 0;
}