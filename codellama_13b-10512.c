//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: decentralized
// Resume Parsing System

#include <stdio.h>
#include <string.h>

// Structures
struct Resume {
  char name[100];
  char email[100];
  char phone[100];
  char address[100];
  char skills[100];
  char education[100];
  char experience[100];
};

// Function to parse a resume
void parseResume(char *resumeText) {
  struct Resume resume;

  // Parse name
  char *name = strtok(resumeText, ",");
  strcpy(resume.name, name);

  // Parse email
  char *email = strtok(NULL, ",");
  strcpy(resume.email, email);

  // Parse phone
  char *phone = strtok(NULL, ",");
  strcpy(resume.phone, phone);

  // Parse address
  char *address = strtok(NULL, ",");
  strcpy(resume.address, address);

  // Parse skills
  char *skills = strtok(NULL, ",");
  strcpy(resume.skills, skills);

  // Parse education
  char *education = strtok(NULL, ",");
  strcpy(resume.education, education);

  // Parse experience
  char *experience = strtok(NULL, ",");
  strcpy(resume.experience, experience);

  // Print parsed resume
  printf("Name: %s\n", resume.name);
  printf("Email: %s\n", resume.email);
  printf("Phone: %s\n", resume.phone);
  printf("Address: %s\n", resume.address);
  printf("Skills: %s\n", resume.skills);
  printf("Education: %s\n", resume.education);
  printf("Experience: %s\n", resume.experience);
}

int main() {
  // Sample resume text
  char resumeText[] = "John Doe,johndoe@email.com,555-555-5555,123 Main St,Java,BS in Computer Science,2 years";

  // Parse resume
  parseResume(resumeText);

  return 0;
}