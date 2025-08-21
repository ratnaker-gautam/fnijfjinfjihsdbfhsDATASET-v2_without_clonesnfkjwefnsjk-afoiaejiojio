//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} resume_t;

resume_t *parse_resume(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return NULL;
    }

    resume_t *resume = malloc(sizeof(resume_t));
    if (!resume) {
        fclose(fp);
        return NULL;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *key = strtok(line, ":");
        if (!key) {
            continue;
        }

        char *value = strtok(NULL, "\n");
        if (!value) {
            continue;
        }

        if (!strcmp(key, "name")) {
            resume->name = strdup(value);
        } else if (!strcmp(key, "email")) {
            resume->email = strdup(value);
        } else if (!strcmp(key, "phone")) {
            resume->phone = strdup(value);
        } else if (!strcmp(key, "address")) {
            resume->address = strdup(value);
        } else if (!strcmp(key, "skills")) {
            resume->skills = strdup(value);
        } else if (!strcmp(key, "experience")) {
            resume->experience = strdup(value);
        } else if (!strcmp(key, "education")) {
            resume->education = strdup(value);
        }
    }

    fclose(fp);
    return resume;
}

void print_resume(resume_t *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    resume_t *resume = parse_resume(argv[1]);
    if (!resume) {
        fprintf(stderr, "Error: Could not parse resume file '%s'\n", argv[1]);
        return 1;
    }

    print_resume(resume);
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->address);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);
    return 0;
}