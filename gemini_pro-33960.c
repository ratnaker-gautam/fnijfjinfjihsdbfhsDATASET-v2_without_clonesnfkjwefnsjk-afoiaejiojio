//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills[10];
    int num_skills;
};

struct resume *parse_resume(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    struct resume *resume = malloc(sizeof(struct resume));
    if (resume == NULL) {
        fclose(file);
        return NULL;
    }

    resume->name = NULL;
    resume->email = NULL;
    resume->phone = NULL;
    resume->num_skills = 0;

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            resume->name = strdup(line + 6);
        } else if (strstr(line, "Email:")) {
            resume->email = strdup(line + 7);
        } else if (strstr(line, "Phone:")) {
            resume->phone = strdup(line + 7);
        } else if (strstr(line, "Skills:")) {
            char *skill = strtok(line + 8, ",");
            while (skill != NULL) {
                resume->skills[resume->num_skills++] = strdup(skill);
                skill = strtok(NULL, ",");
            }
        }
    }

    fclose(file);

    return resume;
}

void print_resume(struct resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->num_skills; i++) {
        printf("%s ", resume->skills[i]);
    }
    printf("\n");
}

int main() {
    struct resume *resume = parse_resume("resume.txt");
    if (resume == NULL) {
        printf("Error parsing resume\n");
        return 1;
    }

    print_resume(resume);

    free(resume->name);
    free(resume->email);
    free(resume->phone);
    for (int i = 0; i < resume->num_skills; i++) {
        free(resume->skills[i]);
    }
    free(resume);

    return 0;
}