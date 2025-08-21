//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char position[50];
    char education[100];
    char skills[100];
} Resume;

void parse_name(char *line, char *name) {
    int i = 0;
    for (; isspace(*line); line++);
    for (; *line && !isspace(*line) && i < 50; line++, i++)
        name[i] = *line;
    name[i] = '\0';
}

void parse_position(char *line, char *position) {
    int i = 0;
    for (; *line && isspace(*line); line++);
    for (; *line && !isspace(*line) && i < 50; line++, i++)
        position[i] = *line;
    position[i] = '\0';
}

void parse_education(char *line, char *education) {
    int i = 0;
    for (; *line && isspace(*line); line++);
    strcpy(education, line);
    for (line++; *line && !isspace(*line); line++, i++)
        education[i] = *line;
    education[i] = '\0';
}

void parse_skills(char *line, char *skills) {
    int i = 0;
    for (; *line && !isspace(*line); line++, i++)
        skills[i] = *line;
    skills[i] = '\0';
}

int main(void) {
    char source[1024] = {0};
    char line[128] = {0};
    char name[50] = {0};
    char position[50] = {0};
    char education[100] = {0};
    char skills[100] = {0};

    FILE *fp = fopen("resume.c", "r");
    if (!fp) {
        fprintf(stderr, "Error: Unable to open file resume.c\n");
        return 1;
    }

    fgets(source, sizeof(source), fp);
    fclose(fp);

    parse_name(source, name);
    printf("Name: %s\n", name);

    parse_position(&source[strlen(name)], position);
    printf("Position: %s\n", position);

    parse_education(&source[strlen(name) + strlen(position)], education);
    printf("Education: %s\n", education);

    parse_skills(&source[strlen(name) + strlen(position) + strlen(education)], skills);
    printf("Skills: %s\n", skills);

    return 0;
}