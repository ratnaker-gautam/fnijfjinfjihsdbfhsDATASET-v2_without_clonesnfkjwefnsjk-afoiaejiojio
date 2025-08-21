//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct resume {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *experience;
  char *education;
} resume;

resume *parse_resume(char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    return NULL;
  }

  char buffer[1024];
  resume *r = malloc(sizeof(resume));
  while (fgets(buffer, sizeof(buffer), file)) {
    char *key = strtok(buffer, ":");
    char *value = strtok(NULL, "\n");
    if (!key || !value) {
      continue;
    }

    if (!strcmp(key, "Name")) {
      r->name = strdup(value);
    } else if (!strcmp(key, "Email")) {
      r->email = strdup(value);
    } else if (!strcmp(key, "Phone")) {
      r->phone = strdup(value);
    } else if (!strcmp(key, "Skills")) {
      r->skills = strdup(value);
    } else if (!strcmp(key, "Experience")) {
      r->experience = strdup(value);
    } else if (!strcmp(key, "Education")) {
      r->education = strdup(value);
    }
  }

  fclose(file);
  return r;
}

void print_resume(resume *r) {
  printf("Name: %s\n", r->name);
  printf("Email: %s\n", r->email);
  printf("Phone: %s\n", r->phone);
  printf("Skills: %s\n", r->skills);
  printf("Experience: %s\n", r->experience);
  printf("Education: %s\n", r->education);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  resume *r = parse_resume(argv[1]);
  if (!r) {
    fprintf(stderr, "Error parsing resume\n");
    return 1;
  }

  print_resume(r);
  free(r);
  return 0;
}