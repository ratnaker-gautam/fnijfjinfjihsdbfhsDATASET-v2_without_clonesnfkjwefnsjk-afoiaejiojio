//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Resume {
  char name[256];
  char address[256];
  char phone[256];
  char email[256];
  char summary[256];
} Resume;

void parse_resume(char *resume_text) {
  Resume resume;
  char *line = strtok(resume_text, "\n");
  char *key, *value;
  int i = 0;

  while (line) {
    key = strtok(line, ":");
    value = strtok(NULL, ":");

    if (strcmp(key, "Name") == 0) {
      strcpy(resume.name, value);
    } else if (strcmp(key, "Address") == 0) {
      strcpy(resume.address, value);
    } else if (strcmp(key, "Phone") == 0) {
      strcpy(resume.phone, value);
    } else if (strcmp(key, "Email") == 0) {
      strcpy(resume.email, value);
    } else if (strcmp(key, "Summary") == 0) {
      strcpy(resume.summary, value);
    }

    line = strtok(NULL, "\n");
    i++;
  }

  printf("Name: %s\n", resume.name);
  printf("Address: %s\n", resume.address);
  printf("Phone: %s\n", resume.phone);
  printf("Email: %s\n", resume.email);
  printf("Summary: %s\n", resume.summary);
}

int main() {
  char resume_text[] = "Name: John Doe\nAddress: 123 Main St.\nPhone: (555) 123-4567\nEmail: john.doe@example.com\nSummary: Experienced software engineer with a strong background in Java and C++.\n";

  parse_resume(resume_text);

  return 0;
}