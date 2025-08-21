//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void parse_resume(char *resume_text) {
  char *name = NULL;
  char *address = NULL;
  char *phone = NULL;
  char *email = NULL;

  // Extract name
  name = strstr(resume_text, "Name:");
  if (name) {
    name += 5; // Skip "Name:" and spaces
    printf("Name: %s\n", name);
  }

  // Extract address
  address = strstr(resume_text, "Address:");
  if (address) {
    address += 8; // Skip "Address:" and spaces
    printf("Address: %s\n", address);
  }

  // Extract phone number
  phone = strstr(resume_text, "Phone:");
  if (phone) {
    phone += 6; // Skip "Phone:" and spaces
    printf("Phone: %s\n", phone);
  }

  // Extract email address
  email = strstr(resume_text, "Email:");
  if (email) {
    email += 7; // Skip "Email:" and spaces
    printf("Email: %s\n", email);
  }

  free(name);
  free(address);
  free(phone);
  free(email);
}

int main() {
  char *resume_text = "John Doe\n123 Main St, New York, NY 10001\n(123) 456-7890\nemail@example.com";

  parse_resume(resume_text);

  return 0;
}