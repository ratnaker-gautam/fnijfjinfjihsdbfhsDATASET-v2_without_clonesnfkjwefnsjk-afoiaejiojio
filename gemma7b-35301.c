//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text) {
  char *name = NULL;
  char *position = NULL;
  char *email = NULL;
  char *phone = NULL;
  char *summary = NULL;

  // Extract name, position, email, and phone from resume text
  name = strstr(resume_text, "Name:");
  if (name) {
    name = name + 5;
  }

  position = strstr(resume_text, "Position:");
  if (position) {
    position = position + 9;
  }

  email = strstr(resume_text, "Email:");
  if (email) {
    email = email + 6;
  }

  phone = strstr(resume_text, "Phone:");
  if (phone) {
    phone = phone + 6;
  }

  // Extract summary from resume text
  summary = strstr(resume_text, "Summary:");
  if (summary) {
    summary = summary + 8;
  }

  // Print extracted information
  printf("Name: %s\n", name);
  printf("Position: %s\n", position);
  printf("Email: %s\n", email);
  printf("Phone: %s\n", phone);
  printf("Summary: %s\n", summary);
}

int main() {
  char resume_text[] = "John Doe\nPosition: Software Engineer\nEmail: john.doe@example.com\nPhone: (123) 456-7890\nSummary: Experienced software engineer with a strong background in Java and C++.";

  parse_resume(resume_text);

  return 0;
}