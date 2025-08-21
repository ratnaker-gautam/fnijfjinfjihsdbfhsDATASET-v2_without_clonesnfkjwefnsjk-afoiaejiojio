//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char education[100];
    char skills[200];
    char experience[500];
} Resume;

void parse_name(char *str, Resume *resume) {
    int i = 0;
    while (str[i] != ':') i++;
    strncpy(resume->name, str + i + 1, strlen(str + i + 1) - i - 1);
}

void parse_education(char *str, Resume *resume) {
    int i = 0;
    while (str[i] != ':') i++;
    strncpy(resume->education, str + i + 1, strlen(str + i + 1) - i - 1);
}

void parse_skills(char *str, Resume *resume) {
    int i = 0;
    int j = 0;
    while (str[i] != ':') i++;
    i++;
    while (str[i] != '\0') {
        if (str[i] == ',') {
            resume->skills[j++] = '\0';
            i++;
            continue;
        }
        resume->skills[j++] = str[i];
        i++;
    }
}

void parse_experience(char *str, Resume *resume) {
    int i = 0;
    int j = 0;
    while (str[i] != ':') i++;
    i++;
    while (str[i] != '\0') {
        resume->experience[j++] = str[i];
        if (str[i] == '.' || str[i] == '\n') {
            resume->experience[j++] = '\0';
            i++;
            continue;
        }
        i++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    Resume my_resume;
    char str[1024];
    int state = 0;

    while (fgets(str, sizeof(str), file) != NULL) {
        if (str[0] == '\0') continue;

        switch (state) {
            case 0:
                if (str[0] == 'N') parse_name(str, &my_resume);
                if (str[0] == 'E') parse_education(str, &my_resume);
                if (str[0] == 'S') parse_skills(str, &my_resume);
                if (str[0] == 'X') parse_experience(str, &my_resume);
                if (str[0] == '\n') state++;
                break;
            case 1:
                printf("Name: %s\n", my_resume.name);
                printf("Education: %s\n", my_resume.education);
                printf("Skills: %s\n", my_resume.skills);
                printf("Experience:\n");
                puts(my_resume.experience);
                state = 0;
                break;
        }
    }

    fclose(file);
    return 0;
}