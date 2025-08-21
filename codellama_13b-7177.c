//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
// Paranoid C Resume Parsing System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EDU_LEN 50
#define MAX_SKILLS_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char education[MAX_EDU_LEN];
    char skills[MAX_SKILLS_LEN];
} Resume;

void parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume));

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "Name:")) {
            strncpy(resume.name, line + 5, MAX_NAME_LEN - 1);
        } else if (strstr(line, "Education:")) {
            strncpy(resume.education, line + 9, MAX_EDU_LEN - 1);
        } else if (strstr(line, "Skills:")) {
            strncpy(resume.skills, line + 6, MAX_SKILLS_LEN - 1);
        }
    }

    fclose(fp);

    printf("Name: %s\n", resume.name);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    parse_resume(argv[1]);

    return 0;
}