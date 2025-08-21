//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
} Resume;

Resume *parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror(filename);
        return NULL;
    }

    Resume *resume = malloc(sizeof(Resume));
    if (resume == NULL) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Name
        if (strncmp(line, "Name: ", 6) == 0) {
            resume->name = strdup(line + 6);
        }

        // Email
        else if (strncmp(line, "Email: ", 7) == 0) {
            resume->email = strdup(line + 7);
        }

        // Phone
        else if (strncmp(line, "Phone: ", 7) == 0) {
            resume->phone = strdup(line + 7);
        }

        // Skills
        else if (strncmp(line, "Skills: ", 8) == 0) {
            resume->skills = strdup(line + 8);
        }

        // Experience
        else if (strncmp(line, "Experience: ", 12) == 0) {
            resume->experience = strdup(line + 12);
        }

        // Education
        else if (strncmp(line, "Education: ", 11) == 0) {
            resume->education = strdup(line + 11);
        }
    }

    fclose(fp);

    return resume;
}

void print_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return 1;
    }

    print_resume(resume);

    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return 0;
}