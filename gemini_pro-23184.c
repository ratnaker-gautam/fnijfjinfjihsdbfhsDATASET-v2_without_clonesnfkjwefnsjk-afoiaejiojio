//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store resume data
typedef struct Resume {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *experience;
  char *education;
} Resume;

// Function to parse a resume file and extract data
Resume parse_resume(char *filename) {
  // Open the resume file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error opening file\n");
    exit(1);
  }

  // Create a new resume struct
  Resume resume;

  // Initialize the resume struct
  resume.name = NULL;
  resume.email = NULL;
  resume.phone = NULL;
  resume.skills = NULL;
  resume.experience = NULL;
  resume.education = NULL;

  // Read the resume file line by line
  char line[1024];
  while (fgets(line, sizeof(line), file)) {

    // Check if the line contains the candidate's name
    if (strstr(line, "Name:")) {
      // Extract the candidate's name
      resume.name = malloc(strlen(line) + 1);
      strcpy(resume.name, line + 6);
    }

    // Check if the line contains the candidate's email address
    else if (strstr(line, "Email:")) {
      // Extract the candidate's email address
      resume.email = malloc(strlen(line) + 1);
      strcpy(resume.email, line + 7);
    }

    // Check if the line contains the candidate's phone number
    else if (strstr(line, "Phone:")) {
      // Extract the candidate's phone number
      resume.phone = malloc(strlen(line) + 1);
      strcpy(resume.phone, line + 7);
    }

    // Check if the line contains the candidate's skills
    else if (strstr(line, "Skills:")) {
      // Extract the candidate's skills
      resume.skills = malloc(strlen(line) + 1);
      strcpy(resume.skills, line + 8);
    }

    // Check if the line contains the candidate's experience
    else if (strstr(line, "Experience:")) {
      // Extract the candidate's experience
      resume.experience = malloc(strlen(line) + 1);
      strcpy(resume.experience, line + 12);
    }

    // Check if the line contains the candidate's education
    else if (strstr(line, "Education:")) {
      // Extract the candidate's education
      resume.education = malloc(strlen(line) + 1);
      strcpy(resume.education, line + 11);
    }
  }

  // Close the resume file
  fclose(file);

  // Return the resume struct
  return resume;
}

// Function to print a resume
void print_resume(Resume resume) {
  // Print the candidate's name
  printf("Name: %s\n", resume.name);

  // Print the candidate's email address
  printf("Email: %s\n", resume.email);

  // Print the candidate's phone number
  printf("Phone: %s\n", resume.phone);

  // Print the candidate's skills
  printf("Skills: %s\n", resume.skills);

  // Print the candidate's experience
  printf("Experience: %s\n", resume.experience);

  // Print the candidate's education
  printf("Education: %s\n", resume.education);
}

// Main function
int main() {
  // Parse the resume file
  Resume resume = parse_resume("resume.txt");

  // Print the resume
  print_resume(resume);

  // Free the memory allocated for the resume
  free(resume.name);
  free(resume.email);
  free(resume.phone);
  free(resume.skills);
  free(resume.experience);
  free(resume.education);

  return 0;
}