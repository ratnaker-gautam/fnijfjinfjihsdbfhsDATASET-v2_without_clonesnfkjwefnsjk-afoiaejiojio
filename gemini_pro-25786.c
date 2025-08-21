//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Some sample resumes
const char *resumes[] = {
  "Jane Doe\n123 Main Street\nAnytown, CA 12345\n(123) 456-7890\njane.doe@example.com\n\nSummary\nI am a highly motivated and experienced software engineer with over 10 years of experience in the design, development, and testing of software applications.\n\nSkills\n- Proficient in Java, C++, and Python\n- Experience with agile development methodologies\n- Strong understanding of software design patterns\n- Excellent communication and interpersonal skills\n\nExperience\nSoftware Engineer\nABC Corporation\n2010 - Present\n- Designed and developed a new customer relationship management (CRM) system\n- Implemented a new data warehouse to improve reporting capabilities\n- Led a team of developers to create a new mobile app\n\nSoftware Engineer\nXYZ Corporation\n2005 - 2010\n- Developed a new e-commerce website\n- Implemented a new payment gateway\n- Integrated the website with a third-party CRM system",

  "John Smith\n456 Elm Street\nAnytown, CA 12345\n(123) 456-7890\njohn.smith@example.com\n\nSummary\nI am a creative and passionate graphic designer with over 5 years of experience in the design and development of marketing materials.\n\nSkills\n- Proficient in Adobe Photoshop, Illustrator, and InDesign\n- Experience with web design and development\n- Strong understanding of typography and color theory\n- Excellent communication and interpersonal skills\n\nExperience\nGraphic Designer\nABC Corporation\n2015 - Present\n- Designed and developed marketing materials for a variety of clients\n- Created a new branding campaign for a major corporation\n- Developed a new website for a non-profit organization\n\nGraphic Designer\nXYZ Corporation\n2010 - 2015\n- Designed and developed marketing materials for a variety of clients\n- Created a new logo for a major corporation\n- Developed a new website for a non-profit organization",

  "Mary Jones\n789 Oak Street\nAnytown, CA 12345\n(123) 456-7890\nmary.jones@example.com\n\nSummary\nI am a highly organized and detail-oriented project manager with over 5 years of experience in the management of software development projects.\n\nSkills\n- Proficient in project management methodologies such as Agile and Waterfall\n- Experience with project planning, budgeting, and tracking\n- Strong understanding of software development lifecycle\n- Excellent communication and interpersonal skills\n\nExperience\nProject Manager\nABC Corporation\n2015 - Present\n- Managed a team of developers to create a new customer relationship management (CRM) system\n- Implemented a new project management tool to improve project visibility\n- Delivered a project on time and within budget\n\nProject Manager\nXYZ Corporation\n2010 - 2015\n- Managed a team of developers to create a new e-commerce website\n- Implemented a new project management tool to improve project visibility\n- Delivered a project on time and within budget"
};

// Parse a resume and extract the following information:
// - Name
// - Address
// - Phone number
// - Email address
// - Summary
// - Skills
// - Experience
struct Resume {
  char *name;
  char *address;
  char *phone_number;
  char *email_address;
  char *summary;
  char *skills;
  char *experience;
};

struct Resume parse_resume(const char *resume) {
  struct Resume r;

  // Extract the name
  char *name = strtok((char *)resume, "\n");
  r.name = strdup(name);

  // Extract the address
  char *address = strtok(NULL, "\n");
  r.address = strdup(address);

  // Extract the phone number
  char *phone_number = strtok(NULL, "\n");
  r.phone_number = strdup(phone_number);

  // Extract the email address
  char *email_address = strtok(NULL, "\n");
  r.email_address = strdup(email_address);

  // Extract the summary
  char *summary = strtok(NULL, "\n\n");
  r.summary = strdup(summary);

  // Extract the skills
  char *skills = strtok(NULL, "\n\n");
  r.skills = strdup(skills);

  // Extract the experience
  char *experience = strtok(NULL, "\n");
  r.experience = strdup(experience);

  return r;
}

// Print the resume information
void print_resume(struct Resume resume) {
  printf("Name: %s\n", resume.name);
  printf("Address: %s\n", resume.address);
  printf("Phone number: %s\n", resume.phone_number);
  printf("Email address: %s\n", resume.email_address);
  printf("Summary: %s\n", resume.summary);
  printf("Skills: %s\n", resume.skills);
  printf("Experience: %s\n", resume.experience);
}

int main() {
  // Parse each resume
  for (int i = 0; i < sizeof(resumes) / sizeof(char *); i++) {
    struct Resume resume = parse_resume(resumes[i]);

    // Print the resume information
    print_resume(resume);

    // Free the memory allocated for the resume
    free(resume.name);
    free(resume.address);
    free(resume.phone_number);
    free(resume.email_address);
    free(resume.summary);
    free(resume.skills);
    free(resume.experience);
  }

  return 0;
}