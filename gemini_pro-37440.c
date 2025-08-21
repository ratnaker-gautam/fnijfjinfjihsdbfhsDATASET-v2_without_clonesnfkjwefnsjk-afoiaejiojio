//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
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

resume_t *parse_resume(FILE *fp) {
    resume_t *resume = malloc(sizeof(resume_t));
    char line[1024];

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "Name:")) {
            resume->name = strdup(strtok(line, ":"));
        } else if (strstr(line, "Email:")) {
            resume->email = strdup(strtok(line, ":"));
        } else if (strstr(line, "Phone:")) {
            resume->phone = strdup(strtok(line, ":"));
        } else if (strstr(line, "Address:")) {
            resume->address = strdup(strtok(line, ":"));
        } else if (strstr(line, "Skills:")) {
            resume->skills = strdup(strtok(line, ":"));
        } else if (strstr(line, "Experience:")) {
            resume->experience = strdup(strtok(line, ":"));
        } else if (strstr(line, "Education:")) {
            resume->education = strdup(strtok(line, ":"));
        }
    }

    return resume;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    resume_t *resume = parse_resume(fp);
    fclose(fp);

    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);

    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->address);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return EXIT_SUCCESS;
}