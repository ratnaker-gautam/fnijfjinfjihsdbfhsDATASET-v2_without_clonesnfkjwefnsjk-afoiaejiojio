//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    int age;
    char gender;
    char education[100];
    char skills[200];
    char experience[500];
} cv_info;

void parse_cv(FILE *fp, cv_info *cv) {
    char line[100], *token;
    int i = 0;

    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, ":");
        if (token != NULL) {
            switch (i) {
                case 0:
                    strcpy(cv->name, token);
                    break;
                case 1:
                    sscanf(line, "%*s:%d", &cv->age);
                    break;
                case 2:
                    cv->gender = line[strlen(line) - 1];
                    break;
                case 3:
                    strcpy(cv->education, line);
                    break;
                case 4:
                    strcpy(cv->skills, line);
                    i = -1;
                    break;
                case 5:
                    strcpy(cv->experience, line);
                    i = -1;
            }
            i++;
        }
    }
}

void print_cv(cv_info cv) {
    printf("-----------------------------------------\n");
    printf("NAME: %s\n", cv.name);
    printf("AGE: %d\n", cv.age);
    printf("GENDER: %c\n", cv.gender);
    printf("EDUCATION: %s\n", cv.education);
    printf("SKILLS: %s\n", cv.skills);
    printf("EXPERIENCE:\n%s\n", cv.experience);
    printf("-----------------------------------------\n");
}

int main(int argc, char **argv) {
    FILE *fp;
    cv_info cv;

    if (argc != 2) {
        printf("Usage: %s <cv_file>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    parse_cv(fp, &cv);
    fclose(fp);

    printf("SHocked to see your CV!\n");
    print_cv(cv);

    return 0;
}