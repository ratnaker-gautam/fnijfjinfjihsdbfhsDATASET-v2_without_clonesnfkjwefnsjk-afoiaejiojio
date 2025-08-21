//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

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

    char line[MAX_LINE_LENGTH];
    char *lines[MAX_LINES];
    int num_lines = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        lines[num_lines++] = strdup(line);
    }

    fclose(fp);

    resume *r = malloc(sizeof(resume));
    r->name = NULL;
    r->email = NULL;
    r->phone = NULL;
    r->skills = NULL;
    r->experience = NULL;
    r->education = NULL;

    for (int i = 0; i < num_lines; i++) {
        char *line = lines[i];
        if (strncmp(line, "Name:", 5) == 0) {
            r->name = strdup(line + 5);
        } else if (strncmp(line, "Email:", 6) == 0) {
            r->email = strdup(line + 6);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            r->phone = strdup(line + 6);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            r->skills = strdup(line + 7);
        } else if (strncmp(line, "Experience:", 11) == 0) {
            r->experience = strdup(line + 11);
        } else if (strncmp(line, "Education:", 10) == 0) {
            r->education = strdup(line + 10);
        }
    }

    for (int i = 0; i < num_lines; i++) {
        free(lines[i]);
    }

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

int main() {
    resume *r = parse_resume("resume.txt");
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