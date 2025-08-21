//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a resume
struct Resume {
  char name[50];
  char email[50];
  char phone[20];
  char summary[200];
  char education[50];
  char experience[50];
  char skills[50];
};

// Function to parse a resume
void parse_resume(struct Resume *resume, char *resume_text) {
  // Split the resume text into lines
  char *line = strtok(resume_text, "\n");

  // Parse each line
  while (line != NULL) {
    if (strstr(line, "Name:") != NULL) {
      // Extract the name
      sscanf(line, "Name: %s", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
      // Extract the email
      sscanf(line, "Email: %s", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
      // Extract the phone number
      sscanf(line, "Phone: %s", resume->phone);
    } else if (strstr(line, "Summary:") != NULL) {
      // Extract the summary
      sscanf(line, "Summary: %s", resume->summary);
    } else if (strstr(line, "Education:") != NULL) {
      // Extract the education
      sscanf(line, "Education: %s", resume->education);
    } else if (strstr(line, "Experience:") != NULL) {
      // Extract the experience
      sscanf(line, "Experience: %s", resume->experience);
    } else if (strstr(line, "Skills:") != NULL) {
      // Extract the skills
      sscanf(line, "Skills: %s", resume->skills);
    }

    // Get the next line
    line = strtok(NULL, "\n");
  }
}

// Main function
int main() {
  // Create a resume structure
  struct Resume resume;

  // Read the resume text
  char resume_text[1000];
  fgets(resume_text, 1000, stdin);

  // Parse the resume
  parse_resume(&resume, resume_text);

  // Print the parsed resume
  printf("Name: %s\n", resume.name);
  printf("Email: %s\n", resume.email);
  printf("Phone: %s\n", resume.phone);
  printf("Summary: %s\n", resume.summary);
  printf("Education: %s\n", resume.education);
  printf("Experience: %s\n", resume.experience);
  printf("Skills: %s\n", resume.skills);

  return 0;
}