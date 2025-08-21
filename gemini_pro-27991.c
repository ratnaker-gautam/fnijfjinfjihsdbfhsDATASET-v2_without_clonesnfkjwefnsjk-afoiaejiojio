//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
} resume;

resume *parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    resume *r = malloc(sizeof(resume));
    if (r == NULL) {
        perror("Error allocating memory");
        fclose(fp);
        return NULL;
    }

    r->name = NULL;
    r->email = NULL;
    r->phone = NULL;
    r->skills = NULL;
    r->experience = NULL;
    r->education = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *key = strtok(line, ":");
        if (key == NULL) {
            continue;
        }

        char *value = strtok(NULL, "\n");
        if (value == NULL) {
            continue;
        }

        if (strcmp(key, "Name") == 0) {
            r->name = strdup(value);
        } else if (strcmp(key, "Email") == 0) {
            r->email = strdup(value);
        } else if (strcmp(key, "Phone") == 0) {
            r->phone = strdup(value);
        } else if (strcmp(key, "Skills") == 0) {
            r->skills = strdup(value);
        } else if (strcmp(key, "Experience") == 0) {
            r->experience = strdup(value);
        } else if (strcmp(key, "Education") == 0) {
            r->education = strdup(value);
        }
    }

    fclose(fp);
    return r;
}

void print_resume(resume *r) {
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Phone: %s\n", r->phone);
    printf("Skills: %s\n", r->skills);
    printf("Experience: %s\n", r->experience);
    printf("Education: %s\n", r->education);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    resume *r = parse_resume(argv[1]);
    if (r == NULL) {
        return 1;
    }

    print_resume(r);

    free(r->name);
    free(r->email);
    free(r->phone);
    free(r->skills);
    free(r->experience);
    free(r->education);
    free(r);

    return 0;
}