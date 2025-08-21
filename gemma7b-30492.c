//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume {
  char name[MAX_NAME_LENGTH];
  char address[MAX_NAME_LENGTH];
  char phone[MAX_NAME_LENGTH];
  char email[MAX_NAME_LENGTH];
  char summary[MAX_NAME_LENGTH];
} Resume;

int main() {
  Resume resume;
  char* resume_text = "John Doe\n123 Main St.\nNew York, NY 10001\n(123) 456-7890\njohn.doe@example.com\nSummary: Highly motivated and experienced professional with a strong background in software engineering.";

  ParseResume(resume, resume_text);

  printf("Name: %s\n", resume.name);
  printf("Address: %s\n", resume.address);
  printf("Phone: %s\n", resume.phone);
  printf("Email: %s\n", resume.email);
  printf("Summary: %s\n", resume.summary);

  return 0;
}

void ParseResume(Resume* resume, char* resume_text) {
  char* line = strtok(resume_text, "\n");
  while (line) {
    char* key = strtok(line, ":");
    char* value = strtok(line, ":") + 1;

    if (strcmp(key, "Name") == 0) {
      strcpy(resume->name, value);
    } else if (strcmp(key, "Address") == 0) {
      strcpy(resume->address, value);
    } else if (strcmp(key, "Phone") == 0) {
      strcpy(resume->phone, value);
    } else if (strcmp(key, "Email") == 0) {
      strcpy(resume->email, value);
    } else if (strcmp(key, "Summary") == 0) {
      strcpy(resume->summary, value);
    }

    line = strtok(NULL, "\n");
  }
}