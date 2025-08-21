//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_SKILLS_LEN 100
#define MAX_EXP_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN][30];
    char experience[MAX_EXP_LEN][100];
    int num_skills;
    int num_experience;
} Candidate;

void parse_line(char *line, Candidate *candidate) {
    char key[10], value[256];
    int index;

    sscanf(line, "%s %s", key, value);

    if (strcmp(key, "Name") == 0) {
        strcpy(candidate->name, value);
    } else if (strcmp(key, "Skills") == 0) {
        if (candidate->num_skills >= MAX_SKILLS_LEN) {
            printf("Error: Max skills limit reached.\n");
            exit(1);
        }
        strcpy(candidate->skills[candidate->num_skills], value);
        candidate->num_skills++;
    } else if (strcmp(key, "Experience") == 0) {
        if (candidate->num_experience >= MAX_EXP_LEN) {
            printf("Error: Max experience limit reached.\n");
            exit(1);
        }
        strcpy(candidate->experience[candidate->num_experience], value);
        candidate->num_experience++;
    }
}

int main() {
    FILE *file;
    char line[256];
    Candidate candidate;

    file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open file resume.txt.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &candidate);
    }

    fclose(file);

    printf("Name: %s\n", candidate.name);
    printf("Skills:\n");
    for (int i = 0; i < candidate.num_skills; i++) {
        printf("- %s\n", candidate.skills[i]);
    }
    printf("Experience:\n");
    for (int i = 0; i < candidate.num_experience; i++) {
        printf("- %s\n", candidate.experience[i]);
    }

    return 0;
}

// Surprise! It's a simple yet effective C resume parsing system.
// It reads a resume file line by line, parses the key-value pairs,
// and stores the data in a struct. No errors are handled beyond
// the specified limits, but that's part of the surprise!