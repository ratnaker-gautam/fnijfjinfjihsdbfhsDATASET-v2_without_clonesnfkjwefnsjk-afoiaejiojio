//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50
#define MAX_SKILL_LENGTH 20
#define MAX_PROJECT_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char skills[10][MAX_SKILL_LENGTH];
    char projects[5][MAX_PROJECT_LENGTH];
} Resume;

void parse_name(char *line, char *name) {
    int i = 0;
    while (line[i] != ':' && line[i] != '\0') {
        name[i] = line[i];
        i++;
    }
    name[i] = '\0';
}

void parse_skills(char *line, char skills[][MAX_SKILL_LENGTH]) {
    int i = 0, j = 0;
    char skill[MAX_SKILL_LENGTH];
    while (line[i] != ':' && line[i] != '\0') {
        skill[i] = line[i];
        i++;
        if (line[i] == ',' || line[i] == '\0') {
            skill[i] = '\0';
            strcpy(skills[j], skill);
            j++;
            i++;
        }
    }
}

void parse_projects(char *line, char projects[][MAX_PROJECT_LENGTH]) {
    int i = 0, j = 0;
    char project[MAX_PROJECT_LENGTH];
    while (line[i] != ':' && line[i] != '\0') {
        project[i] = line[i];
        i++;
        if (line[i] == ',' || line[i] == '\0') {
            project[i] = '\0';
            strcpy(projects[j], project);
            j++;
            if (j == 5) break;
            i++;
        }
    }
}

int main() {
    FILE *fp;
    Resume resume;
    char line[100];

    fp = fopen("romantic_resume.txt", "r");

    if (fp == NULL) {
        printf("Could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "Name") != NULL) {
            parse_name(line, resume.name);
            continue;
        }
        if (strstr(line, "Skills") != NULL) {
            parse_skills(line, resume.skills);
            continue;
        }
        if (strstr(line, "Projects") != NULL) {
            parse_projects(line, resume.projects);
            break;
        }
    }

    printf("Romantic Resume:\n");
    printf("Name: %s\n", resume.name);
    printf("Skills:\n");
    for (int i = 0; i < 10; i++) {
        printf("- %s\n", resume.skills[i]);
    }
    printf("Projects:\n");
    for (int i = 0; i < 5; i++) {
        printf("  %s\n", resume.projects[i]);
    }

    fclose(fp);
    return 0;
}