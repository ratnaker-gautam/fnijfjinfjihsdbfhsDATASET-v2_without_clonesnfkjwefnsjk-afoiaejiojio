//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EXP_LEN 100
#define MAX_SKILL_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char exp[MAX_EXP_LEN];
    char skills[MAX_SKILL_LEN][MAX_SKILL_LEN];
} Resume;

int main() {
    char line[1024];
    char *token;
    Resume currResume;
    int skillsCount = 0;
    int lineNum = 1;

    FILE *resumeFile = fopen("resume.txt", "r");

    if (resumeFile == NULL) {
        printf("Error: Could not open resume file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), resumeFile)) {
        lineNum++;

        if (strstr(line, "Name:") != NULL) { // Parse name
            sscanf(line, "Name:%s", currResume.name);
        } else if (strstr(line, "Experience:") != NULL) { // Parse experience
            sscanf(line, "Experience:%s", currResume.exp);
        } else if (strstr(line, "Skills:") != NULL) { // Parse skills
            skillsCount = 0;
            token = strtok(line, ":");
            token = strtok(NULL, " ");
            while (token != NULL && skillsCount < MAX_SKILL_LEN) {
                strcpy(currResume.skills[skillsCount], token);
                skillsCount++;
                token = strtok(NULL, " ");
            }
        }

        if (strstr(line, "End of Resume") != NULL) { // New resume
            printf("Resume %d:\n", lineNum - 1);
            printf("Name: %s\n", currResume.name);
            printf("Experience: %s\n", currResume.exp);
            for (int i = 0; i < skillsCount; i++) {
                printf("Skill %d: %s\n", i + 1, currResume.skills[i]);
            }
            printf("\n");
            memset(&currResume, 0, sizeof(Resume));
            skillsCount = 0;
        }
    }

    fclose(resumeFile);
    return 0;
}