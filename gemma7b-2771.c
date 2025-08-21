//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Resume {
  char name[20];
  char email[50];
  char phone[20];
  char address[100];
  char summary[200];
};

void parse_resume(char *resume_text) {
  struct Resume resume;
  char *line = strtok(resume_text, "\n");
  while (line) {
    char *key = strstr(line, "Name:");
    char *value = strstr(line, ":");
    if (key && value) {
      key = strchr(key, ":") + 1;
      value = strchr(value, "\n") ? value : strchr(value, ";");
      switch (strcmp(key, "Name")) {
        case 0:
          strcpy(resume.name, value);
          break;
        case 1:
          strcpy(resume.email, value);
          break;
        case 2:
          strcpy(resume.phone, value);
          break;
        case 3:
          strcpy(resume.address, value);
          break;
        case 4:
          strcpy(resume.summary, value);
          break;
      }
    }
    line = strtok(NULL, "\n");
  }
  printf("Name: %s\n", resume.name);
  printf("Email: %s\n", resume.email);
  printf("Phone: %s\n", resume.phone);
  printf("Address: %s\n", resume.address);
  printf("Summary: %s\n", resume.summary);
}

int main() {
  char resume_text[] = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 123-456-7890\nAddress: 123 Main St., New York, NY 10001\nSummary: Experienced software engineer with a strong background in Java and C++.";
  parse_resume(resume_text);
  return 0;
}