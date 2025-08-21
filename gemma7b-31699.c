//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text) {
  char *name = NULL;
  char *email = NULL;
  char *phone = NULL;
  char *address = NULL;

  // Extract the name, email, phone, and address from the resume text
  name = strstr(resume_text, "Name:");
  if (name) {
    name += 5;
  }

  email = strstr(resume_text, "Email:");
  if (email) {
    email += 6;
  }

  phone = strstr(resume_text, "Phone:");
  if (phone) {
    phone += 6;
  }

  address = strstr(resume_text, "Address:");
  if (address) {
    address += 8;
  }

  // Print the extracted information
  if (name) {
    printf("Name: %s\n", name);
  }

  if (email) {
    printf("Email: %s\n", email);
  }

  if (phone) {
    printf("Phone: %s\n", phone);
  }

  if (address) {
    printf("Address: %s\n", address);
  }
}

int main() {
  char resume_text[] = "John Doe\n123 Main St.\nNew York, NY 10001\nPhone: (123) 456-7890\nEmail: john.doe@example.com";

  parse_resume(resume_text);

  return 0;
}