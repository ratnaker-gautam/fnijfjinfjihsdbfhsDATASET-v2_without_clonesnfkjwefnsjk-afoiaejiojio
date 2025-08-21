//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: ultraprecise
#include <stdio.h>
#include <string.h>

typedef struct {
  char name[100];
  char email[100];
  char phone[100];
  char address[100];
  char job[100];
  char education[100];
  char experience[100];
  char skills[100];
} Resume;

void parse_resume(Resume *resume, char *input) {
  // Parse name
  char *name = strtok(input, ",");
  strcpy(resume->name, name);

  // Parse email
  char *email = strtok(NULL, ",");
  strcpy(resume->email, email);

  // Parse phone
  char *phone = strtok(NULL, ",");
  strcpy(resume->phone, phone);

  // Parse address
  char *address = strtok(NULL, ",");
  strcpy(resume->address, address);

  // Parse job
  char *job = strtok(NULL, ",");
  strcpy(resume->job, job);

  // Parse education
  char *education = strtok(NULL, ",");
  strcpy(resume->education, education);

  // Parse experience
  char *experience = strtok(NULL, ",");
  strcpy(resume->experience, experience);

  // Parse skills
  char *skills = strtok(NULL, ",");
  strcpy(resume->skills, skills);
}

int main() {
  Resume resume;
  char input[] = "John Doe,johndoe@email.com,1234567890,123 Main St,Software Engineer,Bachelor's Degree,5 Years";
  parse_resume(&resume, input);

  printf("Name: %s\n", resume.name);
  printf("Email: %s\n", resume.email);
  printf("Phone: %s\n", resume.phone);
  printf("Address: %s\n", resume.address);
  printf("Job: %s\n", resume.job);
  printf("Education: %s\n", resume.education);
  printf("Experience: %s\n", resume.experience);
  printf("Skills: %s\n", resume.skills);

  return 0;
}