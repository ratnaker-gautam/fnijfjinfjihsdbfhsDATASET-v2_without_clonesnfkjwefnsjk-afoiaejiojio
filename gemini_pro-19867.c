//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: retro
// Ye Olde Resume Parser
// By Byte Smith, the Renowned Code Crafter

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_TITLE_LEN 20
#define MAX_SKILL_LEN 20
#define MAX_NUM_SKILLS 10

typedef struct Resume {
  char name[MAX_NAME_LEN];
  char title[MAX_TITLE_LEN];
  char skills[MAX_NUM_SKILLS][MAX_SKILL_LEN];
  int num_skills;
} Resume;

int main() {
  // Declare an array of resumes
  Resume resumes[10];
  int num_resumes = 0;

  // Read the resumes from a file
  FILE *file = fopen("resumes.txt", "r");
  if (!file) {
    printf("Error: Could not open file resumes.txt\n");
    return 1;
  }

  char line[100];
  while (fgets(line, 100, file)) {
    // Parse the name
    char *name = strtok(line, ":");
    if (!name) {
      continue;
    }
    strcpy(resumes[num_resumes].name, name);

    // Parse the title
    char *title = strtok(NULL, ":");
    if (!title) {
      continue;
    }
    strcpy(resumes[num_resumes].title, title);

    // Parse the skills
    int num_skills = 0;
    char *skill;
    while ((skill = strtok(NULL, " ")) != NULL) {
      strcpy(resumes[num_resumes].skills[num_skills], skill);
      num_skills++;
    }
    resumes[num_resumes].num_skills = num_skills;

    num_resumes++;
  }

  fclose(file);

  // Print the resumes
  for (int i = 0; i < num_resumes; i++) {
    printf("Name: %s\n", resumes[i].name);
    printf("Title: %s\n", resumes[i].title);
    printf("Skills: ");
    for (int j = 0; j < resumes[i].num_skills; j++) {
      printf("%s ", resumes[i].skills[j]);
    }
    printf("\n");
  }

  return 0;
}