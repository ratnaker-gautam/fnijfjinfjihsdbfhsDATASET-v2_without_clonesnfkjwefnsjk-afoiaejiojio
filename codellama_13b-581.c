//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
// C Resume Parsing System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_SKILLS_LEN 20
#define MAX_EXPERIENCE_LEN 20

struct resume {
  char name[MAX_NAME_LEN];
  char skills[MAX_SKILLS_LEN];
  char experience[MAX_EXPERIENCE_LEN];
};

void parse_resume(struct resume *resume, char *input) {
  // Split the input string into separate lines
  char *lines[5];
  int i = 0;
  char *line = strtok(input, "\n");
  while (line != NULL) {
    lines[i++] = line;
    line = strtok(NULL, "\n");
  }

  // Extract name
  char *name = lines[0];
  strncpy(resume->name, name, MAX_NAME_LEN);

  // Extract skills
  char *skills = lines[1];
  strncpy(resume->skills, skills, MAX_SKILLS_LEN);

  // Extract experience
  char *experience = lines[2];
  strncpy(resume->experience, experience, MAX_EXPERIENCE_LEN);
}

int main() {
  struct resume resume;
  char input[] = "John Doe\nC, C++, Java\n5 years of experience";
  parse_resume(&resume, input);

  printf("Name: %s\n", resume.name);
  printf("Skills: %s\n", resume.skills);
  printf("Experience: %s\n", resume.experience);

  return 0;
}