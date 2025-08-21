//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

struct word {
    char *text;
    int length;
    int count;
};

struct resume {
    char *name;
    char *email;
    struct word *skills;
    int num_skills;
};

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_skills(struct word *skills, int num_skills) {
    qsort(skills, num_skills, sizeof(struct word), compare_strings);
    printf("Skills:\n");
    for (int i = 0; i < num_skills; i++) {
        printf("%s (%d)\n", skills[i].text, skills[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char *token;
    struct resume resume;
    struct word skills[MAX_WORDS];
    int num_skills = 0;

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (num_skills >= MAX_WORDS) {
                printf("Too many skills.\n");
                exit(1);
            }
            skills[num_skills].text = token;
            skills[num_skills].length = strlen(token);
            skills[num_skills].count = 1;
            num_skills++;
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    resume.name = strtok(line, ",.!?;:");
    resume.email = strtok(NULL, ",.!?;:");
    resume.skills = skills;
    resume.num_skills = num_skills;

    print_skills(resume.skills, resume.num_skills);

    return 0;
}