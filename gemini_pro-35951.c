//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  char *email;
  char *phone;
  char *skills;
} Candidate;

typedef struct {
  char *name;
  char *title;
  char *company;
  char *start_date;
  char *end_date;
} Job;

typedef struct {
  char *name;
  char *degree;
  char *university;
  char *start_date;
  char *end_date;
} Education;

int main() {
  // Create a list of candidates
  Candidate candidates[] = {
    { "John Doe", "john.doe@example.com", "555-123-4567", "C++, Java, Python" },
    { "Jane Smith", "jane.smith@example.com", "555-234-5678", "C#, VB.NET, SQL" },
    { "John Doe", "john.doe@example.com", "555-123-4567", "C++, Java, Python" },
  };

  // Create a list of jobs
  Job jobs[] = {
    { "Software Engineer", "Google", "2015-01-01", "2017-12-31" },
    { "Software Developer", "Microsoft", "2013-01-01", "2015-12-31" },
    { "Software Engineer", "Apple", "2017-01-01", "2019-12-31" },
  };

  // Create a list of education
  Education education[] = {
    { "Computer Science", "Stanford University", "2011-01-01", "2015-12-31" },
    { "Computer Engineering", "MIT", "2007-01-01", "2011-12-31" },
    { "Computer Science", "UC Berkeley", "2003-01-01", "2007-12-31" },
  };

  // Iterate over the list of candidates
  for (int i = 0; i < sizeof(candidates) / sizeof(Candidate); i++) {
    // Print the candidate's name
    printf("Candidate: %s\n", candidates[i].name);

    // Print the candidate's email address
    printf("Email: %s\n", candidates[i].email);

    // Print the candidate's phone number
    printf("Phone: %s\n", candidates[i].phone);

    // Print the candidate's skills
    printf("Skills: %s\n", candidates[i].skills);

    // Iterate over the list of jobs
    for (int j = 0; j < sizeof(jobs) / sizeof(Job); j++) {
      // Check if the candidate has worked for the company
      if (strcmp(candidates[i].name, jobs[j].name) == 0) {
        // Print the job title
        printf("Job Title: %s\n", jobs[j].title);

        // Print the company name
        printf("Company: %s\n", jobs[j].company);

        // Print the start date
        printf("Start Date: %s\n", jobs[j].start_date);

        // Print the end date
        printf("End Date: %s\n", jobs[j].end_date);
      }
    }

    // Iterate over the list of education
    for (int k = 0; k < sizeof(education) / sizeof(Education); k++) {
      // Check if the candidate has studied at the university
      if (strcmp(candidates[i].name, education[k].name) == 0) {
        // Print the degree
        printf("Degree: %s\n", education[k].degree);

        // Print the university name
        printf("University: %s\n", education[k].university);

        // Print the start date
        printf("Start Date: %s\n", education[k].start_date);

        // Print the end date
        printf("End Date: %s\n", education[k].end_date);
      }
    }

    // Print a newline
    printf("\n");
  }

  return 0;
}