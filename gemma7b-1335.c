//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text) {
  char *name = NULL;
  char *address = NULL;
  char *phone = NULL;
  char *email = NULL;
  char *summary = NULL;

  // Extract name
  name = strstr(resume_text, "Name:");
  if (name) {
    name += 5;
    while (*name && *name != '\n') {
      name++;
    }
  }

  // Extract address
  address = strstr(resume_text, "Address:");
  if (address) {
    address += 8;
    while (*address && *address != '\n') {
      address++;
    }
  }

  // Extract phone
  phone = strstr(resume_text, "Phone:");
  if (phone) {
    phone += 6;
    while (*phone && *phone != '\n') {
      phone++;
    }
  }

  // Extract email
  email = strstr(resume_text, "Email:");
  if (email) {
    email += 6;
    while (*email && *email != '\n') {
      email++;
    }
  }

  // Extract summary
  summary = strstr(resume_text, "Summary:");
  if (summary) {
    summary += 8;
    while (*summary && *summary != '\n') {
      summary++;
    }
  }

  // Print extracted information
  printf("Name: %s\n", name);
  printf("Address: %s\n", address);
  printf("Phone: %s\n", phone);
  printf("Email: %s\n", email);
  printf("Summary: %s\n", summary);
}

int main() {
  char resume_text[] = "John Doe\n123 Main St.\nNew York, NY 10001\n(123) 456-7890\njohn.doe@example.com\nSummary:\nJohn Doe is a highly motivated and experienced professional with a strong background in software engineering.";

  parse_resume(resume_text);

  return 0;
}