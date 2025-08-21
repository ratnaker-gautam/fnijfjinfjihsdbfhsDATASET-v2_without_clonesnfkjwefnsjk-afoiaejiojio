//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_SKILLS_LEN 200
#define MAX_EXPERIENCE_LEN 500

typedef struct {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN];
    char experience[MAX_EXPERIENCE_LEN];
} Resume;

Resume *parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    Resume *resume = malloc(sizeof(Resume));
    if (resume == NULL) {
        fprintf(stderr, "Error allocating memory for resume\n");
        fclose(fp);
        return NULL;
    }

    char line[1024];
    while (fgets(line, 1024, fp) != NULL) {
        char *key = strtok(line, ":");
        if (key == NULL) {
            continue;
        }

        char *value = strtok(NULL, "\n");
        if (value == NULL) {
            continue;
        }

        if (strcmp(key, "name") == 0) {
            strcpy(resume->name, value);
        } else if (strcmp(key, "skills") == 0) {
            strcpy(resume->skills, value);
        } else if (strcmp(key, "experience") == 0) {
            strcpy(resume->experience, value);
        }
    }

    fclose(fp);
    return resume;
}

void print_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    Resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return 1;
    }

    print_resume(resume);

    free(resume);
    return 0;
}