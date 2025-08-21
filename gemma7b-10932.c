//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

typedef struct Candidate {
  char name[MAX_NAME_LENGTH];
  char experience[MAX_EXPERIENCE_LENGTH];
  int age;
  float salary;
} Candidate;

Candidate parse_resume(char *resume_text) {
  Candidate candidate;
  char *name_start, *experience_start, *age_start, *salary_start;

  // Parse name
  name_start = strstr(resume_text, "Name:");
  if (name_start) {
    name_start += 5; // Skip "Name:" and space
    strncpy(candidate.name, name_start, MAX_NAME_LENGTH - 1);
  }

  // Parse experience
  experience_start = strstr(resume_text, "Experience:");
  if (experience_start) {
    experience_start += 9; // Skip "Experience:" and space
    strncpy(candidate.experience, experience_start, MAX_EXPERIENCE_LENGTH - 1);
  }

  // Parse age
  age_start = strstr(resume_text, "Age:");
  if (age_start) {
    age_start += 4; // Skip "Age:" and space
    candidate.age = atoi(age_start);
  }

  // Parse salary
  salary_start = strstr(resume_text, "Salary:");
  if (salary_start) {
    salary_start += 6; // Skip "Salary:" and space
    candidate.salary = atof(salary_start);
  }

  return candidate;
}

int main() {
  char resume_text[] = "Name: John Doe\nExperience: Software Engineer at Google\nAge: 25\nSalary: $100,000";
  Candidate candidate = parse_resume(resume_text);

  printf("Name: %s\n", candidate.name);
  printf("Experience: %s\n", candidate.experience);
  printf("Age: %d\n", candidate.age);
  printf("Salary: $%.2f\n", candidate.salary);

  return 0;
}