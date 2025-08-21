//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct resume {
    char *name;
    int age;
    char *skills;
    char *experience;
    char *education;
};

struct resume *parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    struct resume *resume = malloc(sizeof(struct resume));

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "Name: ")) {
            resume->name = strdup(line + 6);
        } else if (strstr(line, "Age: ")) {
            resume->age = atoi(line + 5);
        } else if (strstr(line, "Skills: ")) {
            resume->skills = strdup(line + 8);
        } else if (strstr(line, "Experience: ")) {
            resume->experience = strdup(line + 12);
        } else if (strstr(line, "Education: ")) {
            resume->education = strdup(line + 11);
        }
    }

    fclose(fp);

    return resume;
}

void print_resume(struct resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Age: %d\n", resume->age);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    struct resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        fprintf(stderr, "Error parsing resume\n");
        return 1;
    }

    print_resume(resume);

    free(resume->name);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return 0;
}