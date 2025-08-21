//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000

// Define the structure of a resume
typedef struct {
  char name[MAX_RESUME_LENGTH];
  char address[MAX_RESUME_LENGTH];
  char phone_number[MAX_RESUME_LENGTH];
  char email[MAX_RESUME_LENGTH];
  char education[MAX_RESUME_LENGTH];
  char work_experience[MAX_RESUME_LENGTH];
} Resume;

// Function to parse a resume
void parse_resume(Resume *resume, char *raw_resume) {
  char *token = strtok(raw_resume, "\n");
  while (token!= NULL) {
    if (strncmp(token, "Name:", 5) == 0) {
      strncpy(resume->name, token + 6, MAX_RESUME_LENGTH);
    } else if (strncmp(token, "Address:", 8) == 0) {
      strncpy(resume->address, token + 9, MAX_RESUME_LENGTH);
    } else if (strncmp(token, "Phone Number:", 14) == 0) {
      strncpy(resume->phone_number, token + 15, MAX_RESUME_LENGTH);
    } else if (strncmp(token, "Email:", 6) == 0) {
      strncpy(resume->email, token + 7, MAX_RESUME_LENGTH);
    } else if (strncmp(token, "Education:", 9) == 0) {
      strncpy(resume->education, token + 10, MAX_RESUME_LENGTH);
    } else if (strncmp(token, "Work Experience:", 15) == 0) {
      strncpy(resume->work_experience, token + 16, MAX_RESUME_LENGTH);
    }
    token = strtok(NULL, "\n");
  }
}

// Function to print a resume
void print_resume(Resume *resume) {
  printf("Name: %s\n", resume->name);
  printf("Address: %s\n", resume->address);
  printf("Phone Number: %s\n", resume->phone_number);
  printf("Email: %s\n", resume->email);
  printf("Education: %s\n", resume->education);
  printf("Work Experience: %s\n", resume->work_experience);
}

// Main function
int main() {
  char raw_resume[MAX_RESUME_LENGTH];
  Resume resume;

  // Get the raw resume from the user
  printf("Enter your resume:\n");
  fgets(raw_resume, MAX_RESUME_LENGTH, stdin);

  // Parse the resume
  parse_resume(&resume, raw_resume);

  // Print the resume
  printf("Your parsed resume:\n");
  print_resume(&resume);

  return 0;
}