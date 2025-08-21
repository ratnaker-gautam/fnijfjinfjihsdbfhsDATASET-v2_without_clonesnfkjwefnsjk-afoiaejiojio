//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NAME_LEN 50
#define MAX_SKILL_LEN 20

struct resume {
    char name[MAX_NAME_LEN];
    char skills[10][MAX_SKILL_LEN];
    int num_skills;
};

struct resume_parser {
    FILE *fp;
    char line[1024];
    int line_num;
    char *name;
    char **skills;
    int num_skills;
};

struct resume_parser *create_resume_parser(FILE *fp) {
    struct resume_parser *parser = malloc(sizeof(struct resume_parser));
    parser->fp = fp;
    parser->line_num = 0;
    parser->name = NULL;
    parser->skills = NULL;
    parser->num_skills = 0;
    return parser;
}

void destroy_resume_parser(struct resume_parser *parser) {
    free(parser->name);
    for (int i = 0; i < parser->num_skills; i++) {
        free(parser->skills[i]);
    }
    free(parser->skills);
    free(parser);
}

int next_line(struct resume_parser *parser) {
    if (fgets(parser->line, sizeof(parser->line), parser->fp) == NULL) {
        return 0;
    }
    parser->line_num++;
    return 1;
}

int parse_name(struct resume_parser *parser) {
    char *line = parser->line;
    char *name = strtok(line, ":");
    if (name == NULL) {
        fprintf(stderr, "Error: Invalid name format on line %d\n", parser->line_num);
        return 0;
    }
    name = strtok(NULL, "\n");
    if (name == NULL) {
        fprintf(stderr, "Error: Invalid name format on line %d\n", parser->line_num);
        return 0;
    }
    parser->name = strdup(name);
    return 1;
}

int parse_skills(struct resume_parser *parser) {
    char *line = parser->line;
    char *skill = strtok(line, ",");
    while (skill != NULL) {
        skill = strtok(NULL, ",");
        if (skill != NULL) {
            parser->skills[parser->num_skills] = strdup(skill);
            parser->num_skills++;
        }
    }
    return 1;
}

int parse_resume(struct resume_parser *parser, struct resume *resume) {
    if (!next_line(parser)) {
        return 0;
    }
    if (!parse_name(parser)) {
        return 0;
    }
    strcpy(resume->name, parser->name);
    while (next_line(parser)) {
        if (!parse_skills(parser)) {
            return 0;
        }
        for (int i = 0; i < parser->num_skills; i++) {
            strcpy(resume->skills[i], parser->skills[i]);
        }
        resume->num_skills = parser->num_skills;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s resume.txt\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    struct resume_parser *parser = create_resume_parser(fp);
    struct resume resume;
    if (!parse_resume(parser, &resume)) {
        fprintf(stderr, "Error: Could not parse resume\n");
        destroy_resume_parser(parser);
        fclose(fp);
        return 1;
    }
    printf("Name: %s\n", resume.name);
    printf("Skills:\n");
    for (int i = 0; i < resume.num_skills; i++) {
        printf(" - %s\n", resume.skills[i]);
    }
    destroy_resume_parser(parser);
    fclose(fp);
    return 0;
}