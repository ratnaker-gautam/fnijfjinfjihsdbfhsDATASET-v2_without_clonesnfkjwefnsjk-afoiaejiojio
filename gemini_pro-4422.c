//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

struct resume {
  char *name;
  char *email;
  char *phone;
  char *address;
  char *skills;
  char *experience;
  char *education;
};

struct resume *parse_resume(FILE *fp) {
  char line[MAX_LINE_LENGTH];
  struct resume *r = malloc(sizeof(struct resume));

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    if (line[0] == '\n' || line[0] == '\r') {
      continue;
    }

    if (strstr(line, "Name:")) {
      r->name = strdup(strtok(line, ":"));
    } else if (strstr(line, "Email:")) {
      r->email = strdup(strtok(line, ":"));
    } else if (strstr(line, "Phone:")) {
      r->phone = strdup(strtok(line, ":"));
    } else if (strstr(line, "Address:")) {
      r->address = strdup(strtok(line, ":"));
    } else if (strstr(line, "Skills:")) {
      r->skills = strdup(strtok(line, ":"));
    } else if (strstr(line, "Experience:")) {
      r->experience = strdup(strtok(line, ":"));
    } else if (strstr(line, "Education:")) {
      r->education = strdup(strtok(line, ":"));
    }
  }

  return r;
}

void print_resume(struct resume *r) {
  printf("Name: %s\n", r->name);
  printf("Email: %s\n", r->email);
  printf("Phone: %s\n", r->phone);
  printf("Address: %s\n", r->address);
  printf("Skills: %s\n", r->skills);
  printf("Experience: %s\n", r->experience);
  printf("Education: %s\n", r->education);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s resume.txt\n", argv[0]);
    exit(1);
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  struct resume *r = parse_resume(fp);
  fclose(fp);

  print_resume(r);

  return 0;
}