//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: innovative
// Resume Parsing System

#include <stdio.h>
#include <string.h>

// Function to parse a resume and extract information
void parse_resume(char *resume) {
  char *name, *email, *phone, *education, *skills, *experience;
  char *line = strtok(resume, "\n");

  while (line != NULL) {
    // Extract name
    if (strstr(line, "Name:") != NULL) {
      name = strtok(line, ":");
      printf("Name: %s\n", name);
    }

    // Extract email
    if (strstr(line, "Email:") != NULL) {
      email = strtok(line, ":");
      printf("Email: %s\n", email);
    }

    // Extract phone number
    if (strstr(line, "Phone:") != NULL) {
      phone = strtok(line, ":");
      printf("Phone: %s\n", phone);
    }

    // Extract education
    if (strstr(line, "Education:") != NULL) {
      education = strtok(line, ":");
      printf("Education: %s\n", education);
    }

    // Extract skills
    if (strstr(line, "Skills:") != NULL) {
      skills = strtok(line, ":");
      printf("Skills: %s\n", skills);
    }

    // Extract experience
    if (strstr(line, "Experience:") != NULL) {
      experience = strtok(line, ":");
      printf("Experience: %s\n", experience);
    }

    line = strtok(NULL, "\n");
  }
}

int main() {
  char resume[] = "Name: John Doe\nEmail: johndoe@example.com\nPhone: 555-555-5555\nEducation: BS in Computer Science\nSkills: C, Java, Python\nExperience: 5 years of experience in software development";
  parse_resume(resume);
  return 0;
}