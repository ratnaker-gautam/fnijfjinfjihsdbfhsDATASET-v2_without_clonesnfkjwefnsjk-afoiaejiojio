//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LENGTH 10000
#define MAX_SKILLS_COUNT 100
#define MAX_SKILLS_LENGTH 50

struct Skill {
  char *name;
  int level;
};

struct Resume {
  char *name;
  char *email;
  char *phone;
  char *address;
  char *summary;
  char *work_experience[10];
  int work_experience_count;
  struct Skill skills[MAX_SKILLS_COUNT];
  int skills_count;
};

void parse_resume(FILE *file, struct Resume *resume) {
  char buffer[MAX_RESUME_LENGTH];

  while (fgets(buffer, MAX_RESUME_LENGTH, file)) {
    char *key, *value;

    if ((key = strtok(buffer, ":")) && (value = strtok(NULL, "\n"))) {
      if (strcmp(key, "Name") == 0) {
        resume->name = strdup(value);
      } else if (strcmp(key, "Email") == 0) {
        resume->email = strdup(value);
      } else if (strcmp(key, "Phone") == 0) {
        resume->phone = strdup(value);
      } else if (strcmp(key, "Address") == 0) {
        resume->address = strdup(value);
      } else if (strcmp(key, "Summary") == 0) {
        resume->summary = strdup(value);
      } else if (strcmp(key, "Work Experience") == 0) {
        while ((value = strtok(NULL, "\n"))) {
          resume->work_experience[resume->work_experience_count++] = strdup(value);
        }
      } else if (strcmp(key, "Skills") == 0) {
        while ((value = strtok(NULL, "\n"))) {
          char *skill_name = strtok(value, ",");
          char *skill_level = strtok(NULL, ",");
          int level = atoi(skill_level);
          resume->skills[resume->skills_count].name = strdup(skill_name);
          resume->skills[resume->skills_count].level = level;
          resume->skills_count++;
        }
      }
    }
  }
}

void print_resume(struct Resume *resume) {
  printf("Name: %s\n", resume->name);
  printf("Email: %s\n", resume->email);
  printf("Phone: %s\n", resume->phone);
  printf("Address: %s\n", resume->address);
  printf("Summary: %s\n", resume->summary);
  printf("Work Experience:\n");
  for (int i = 0; i < resume->work_experience_count; i++) {
    printf("  - %s\n", resume->work_experience[i]);
  }
  printf("Skills:\n");
  for (int i = 0; i < resume->skills_count; i++) {
    printf("  - %s (%d)\n", resume->skills[i].name, resume->skills[i].level);
  }
}

int main() {
  FILE *file = fopen("resume.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  struct Resume resume;
  parse_resume(file, &resume);
  print_resume(&resume);

  fclose(file);

  return EXIT_SUCCESS;
}