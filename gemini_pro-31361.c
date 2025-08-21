//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_TOKENS 100

typedef struct {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *experience;
  char *education;
} resume;

int main() {
  FILE *fp;
  char line[MAX_LINE_LENGTH];
  char *tokens[MAX_NUM_TOKENS];
  int num_tokens;
  resume r;

  fp = fopen("resume.txt", "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening resume file\n");
    return EXIT_FAILURE;
  }

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    num_tokens = tokenize(line, tokens, MAX_NUM_TOKENS);
    if (num_tokens == 0) {
      continue;
    }

    if (strcmp(tokens[0], "name") == 0) {
      r.name = strdup(tokens[1]);
    } else if (strcmp(tokens[0], "email") == 0) {
      r.email = strdup(tokens[1]);
    } else if (strcmp(tokens[0], "phone") == 0) {
      r.phone = strdup(tokens[1]);
    } else if (strcmp(tokens[0], "skills") == 0) {
      r.skills = strdup(tokens[1]);
    } else if (strcmp(tokens[0], "experience") == 0) {
      r.experience = strdup(tokens[1]);
    } else if (strcmp(tokens[0], "education") == 0) {
      r.education = strdup(tokens[1]);
    }
  }

  fclose(fp);

  printf("Name: %s\n", r.name);
  printf("Email: %s\n", r.email);
  printf("Phone: %s\n", r.phone);
  printf("Skills: %s\n", r.skills);
  printf("Experience: %s\n", r.experience);
  printf("Education: %s\n", r.education);

  return EXIT_SUCCESS;
}

int tokenize(char *line, char **tokens, int max_num_tokens) {
  int i = 0;
  char *token;

  token = strtok(line, " ");
  while (token != NULL && i < max_num_tokens) {
    tokens[i] = token;
    i++;
    token = strtok(NULL, " ");
  }

  return i;
}