//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_SKILLS_LEN 100
#define MAX_EXPERIENCE_LEN 200

struct Candidate {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN][20];
    int num_skills;
    char experience[MAX_EXPERIENCE_LEN];
};

void parseName(char *line, char *name) {
    int i = 0;
    for (; isspace(*line); line++);
    for (; isalnum(*line) || *line == '_' || *line == ' '; line++, i++) {
        name[i] = *line;
        if (i == MAX_NAME_LEN - 1) break;
    }
    name[i] = '\0';
}

void parseSkills(char *line, char skills[][20], int *num_skills) {
    int i = 0, j = 0;
    for (; isspace(*line); line++);
    for (; *line != ':' && *line != '\0'; line++, i++) {
        for (j = 0; j < i && skills[j][0] != '\0'; j++);
        strncpy(skills[j], line, 20);
        skills[j][19] = '\0';
        if (i == MAX_SKILLS_LEN * 2 - 1) {
            *num_skills = i / (20 + 1);
            break;
        }
    }
    *num_skills = i / (20 + 1);
}

void parseExperience(char *line, char experience[]) {
    int i = 0;
    for (; isspace(*line); line++);
    for (; *line != ':' && *line != '\0'; line++, i++) {
        experience[i] = *line;
    }
    experience[i] = '\0';
}

int main() {
    FILE *file;
    char line[100];
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN][20];
    int num_skills;
    char experience[MAX_EXPERIENCE_LEN];
    struct Candidate candidate;

    file = fopen("resumes.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        parseName(line, name);
        printf("Name: %s\n", name);
        parseSkills(line, skills, &num_skills);
        printf("Skills: ");
        for (int i = 0; i < num_skills; i++) {
            printf("%s ", skills[i]);
        }
        printf("\n");
        parseExperience(line, experience);
        printf("Experience: %s\n\n", experience);
    }

    fclose(file);
    return 0;
}