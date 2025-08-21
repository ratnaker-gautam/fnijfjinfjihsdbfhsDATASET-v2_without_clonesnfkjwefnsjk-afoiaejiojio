//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the resume parsing function
void parse_resume(char *resume_text)
{
  // Extract the candidate's name
  char *name = strstr(resume_text, "Name:");
  if (name)
  {
    name += 5;
    printf("Candidate's name: %s\n", name);
  }

  // Extract the candidate's address
  char *address = strstr(resume_text, "Address:");
  if (address)
  {
    address += 8;
    printf("Candidate's address: %s\n", address);
  }

  // Extract the candidate's phone number
  char *phone = strstr(resume_text, "Phone Number:");
  if (phone)
  {
    phone += 12;
    printf("Candidate's phone number: %s\n", phone);
  }

  // Extract the candidate's email address
  char *email = strstr(resume_text, "Email Address:");
  if (email)
  {
    email += 11;
    printf("Candidate's email address: %s\n", email);
  }
}

int main()
{
  // Get the resume text from the user
  char resume_text[1000];
  printf("Enter the resume text: ");
  fgets(resume_text, 1000, stdin);

  // Parse the resume
  parse_resume(resume_text);

  return 0;
}