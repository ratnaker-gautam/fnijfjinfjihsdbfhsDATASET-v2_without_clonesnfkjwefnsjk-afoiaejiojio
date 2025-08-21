//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct resume_entry {
  char name[MAX_NAME_LENGTH];
  char email[MAX_NAME_LENGTH];
  char phone[MAX_NAME_LENGTH];
  char address[MAX_NAME_LENGTH];
  char summary[MAX_NAME_LENGTH];
} resume_entry;

int main() {
  resume_entry my_resume;
  my_resume.name[0] = 'J';
  my_resume.name[1] = 'a';
  my_resume.name[2] = 'c';
  my_resume.name[3] = 'o';
  my_resume.name[4] = '\0';

  my_resume.email[0] = 'j';
  my_resume.email[1] = 'a';
  my_resume.email[2] = 'c';
  my_resume.email[3] = 'o@';
  my_resume.email[4] = 'gmail.com';

  my_resume.phone[0] = '5';
  my_resume.phone[1] = '5';
  my_resume.phone[2] = '1';
  my_resume.phone[3] = '2';
  my_resume.phone[4] = '\0';

  my_resume.address[0] = '123';
  my_resume.address[1] = 'Main St.';
  my_resume.address[2] = 'Anytown';
  my_resume.address[3] = 'CA 12345';

  my_resume.summary[0] = 'Highly';
  my_resume.summary[1] = 'motivated';
  my_resume.summary[2] = 'and';
  my_resume.summary[3] = 'results-oriented';
  my_resume.summary[4] = '\0';

  printf("Name: %s\n", my_resume.name);
  printf("Email: %s\n", my_resume.email);
  printf("Phone: %s\n", my_resume.phone);
  printf("Address: %s\n", my_resume.address);
  printf("Summary: %s\n", my_resume.summary);

  return 0;
}