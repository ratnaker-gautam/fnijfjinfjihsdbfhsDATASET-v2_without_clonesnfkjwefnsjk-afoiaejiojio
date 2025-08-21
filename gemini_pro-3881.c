//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_FIELD_LEN 100
#define MAX_SKILLS_LEN 200
#define MAX_EXPERIENCE_LEN 200
#define MAX_EDUCATION_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN];
    char experience[MAX_EXPERIENCE_LEN];
    char education[MAX_EDUCATION_LEN];
} resume_t;

resume_t parse_resume(const char *filename) {
    FILE *fp;
    char buf[1024];
    resume_t resume = {0};

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(buf, sizeof(buf), fp)) {
        char *ptr;

        ptr = strstr(buf, "Name:");
        if (ptr) {
            sscanf(ptr + strlen("Name: "), "%s", resume.name);
        }

        ptr = strstr(buf, "Skills:");
        if (ptr) {
            sscanf(ptr + strlen("Skills: "), "%s", resume.skills);
        }

        ptr = strstr(buf, "Experience:");
        if (ptr) {
            sscanf(ptr + strlen("Experience: "), "%s", resume.experience);
        }

        ptr = strstr(buf, "Education:");
        if (ptr) {
            sscanf(ptr + strlen("Education: "), "%s", resume.education);
        }
    }

    fclose(fp);

    return resume;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    resume_t resume = parse_resume(argv[1]);

    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);

    return EXIT_SUCCESS;
}