//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LEN 100
#define MAX_NAME_LEN 50
#define MAX_TITLE_LEN 50
#define MAX_LOCATION_LEN 50
#define MAX_EXPERIENCE_LEN 50

typedef struct {
  char name[MAX_NAME_LEN];
  char title[MAX_TITLE_LEN];
  char location[MAX_LOCATION_LEN];
  char experience[MAX_EXPERIENCE_LEN];
} Resume;

int parse_resume(char *line, Resume *resume) {
  char *token;
  int count = 0;

  token = strtok(line, " ");
  while (token != NULL) {
    if (count == 0) {
      strcpy(resume->name, token);
    } else if (count == 1) {
      strcpy(resume->title, token);
    } else if (count == 2) {
      strcpy(resume->location, token);
    } else if (count == 3) {
      strcpy(resume->experience, token);
    }
    token = strtok(NULL, " ");
    count++;
  }

  return 0;
}

int main() {
  Resume resume;
  char line[MAX_LINE_LEN];

  while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
    parse_resume(line, &resume);
    printf("Name: %s\n", resume.name);
    printf("Title: %s\n", resume.title);
    printf("Location: %s\n", resume.location);
    printf("Experience: %s\n", resume.experience);
  }

  return 0;
}