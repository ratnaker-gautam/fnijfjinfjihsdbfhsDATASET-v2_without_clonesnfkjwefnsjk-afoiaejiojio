//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_WORDS 100
#define MAX_SKILLS 100

typedef struct {
  char *name;
  char *email;
  char *phone;
  char *address;
  char *summary;
  char *skills[MAX_SKILLS];
  int num_skills;
} resume;

int main() {
  FILE *fp;
  char line[MAX_LINES][MAX_WORDS];
  int num_lines = 0;
  resume r;

  fp = fopen("resume.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  while (fgets(line[num_lines], MAX_WORDS, fp)) {
    num_lines++;
  }

  fclose(fp);

  r.name = strtok(line[0], " ");
  r.email = strtok(NULL, " ");
  r.phone = strtok(NULL, " ");
  r.address = strtok(NULL, "\n");

  r.summary = malloc(strlen(line[1]) + 1);
  strcpy(r.summary, line[1]);

  r.num_skills = 0;
  for (int i = 2; i < num_lines; i++) {
    char *skill = strtok(line[i], "\n");
    if (skill != NULL) {
      r.skills[r.num_skills] = malloc(strlen(skill) + 1);
      strcpy(r.skills[r.num_skills], skill);
      r.num_skills++;
    }
  }

  printf("Name: %s\n", r.name);
  printf("Email: %s\n", r.email);
  printf("Phone: %s\n", r.phone);
  printf("Address: %s\n", r.address);
  printf("Summary: %s\n", r.summary);
  printf("Skills: ");
  for (int i = 0; i < r.num_skills; i++) {
    printf("%s ", r.skills[i]);
  }
  printf("\n");

  for (int i = 0; i < r.num_skills; i++) {
    free(r.skills[i]);
  }
  free(r.summary);

  return EXIT_SUCCESS;
}