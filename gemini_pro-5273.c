//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  char *email;
  char *phone;
  char *skills;
} resume;

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <resume file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[1024];
  resume r;
  while (fgets(line, sizeof(line), fp)) {
    if (line[0] == '\n') {
      continue;
    } else if (strncmp(line, "Name:", 5) == 0) {
      r.name = strdup(line + 5);
    } else if (strncmp(line, "Email:", 6) == 0) {
      r.email = strdup(line + 6);
    } else if (strncmp(line, "Phone:", 6) == 0) {
      r.phone = strdup(line + 6);
    } else if (strncmp(line, "Skills:", 7) == 0) {
      r.skills = strdup(line + 7);
    }
  }

  fclose(fp);

  printf("Name: %s\n", r.name);
  printf("Email: %s\n", r.email);
  printf("Phone: %s\n", r.phone);
  printf("Skills: %s\n", r.skills);

  free(r.name);
  free(r.email);
  free(r.phone);
  free(r.skills);

  return EXIT_SUCCESS;
}