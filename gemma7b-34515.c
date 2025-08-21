//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <string.h>

void parseResume(char **resume, int index) {
  if (index >= (*resume) - 1) {
    return;
  }

  switch ((*resume)[index]) {
    case 'N':
      parseName(resume, index);
      break;
    case 'A':
      parseAddress(resume, index);
      break;
    case 'P':
      parsePhone(resume, index);
      break;
    case 'E':
      parseEmail(resume, index);
      break;
    default:
      index++;
      parseResume(resume, index);
  }
}

void parseName(char **resume, int index) {
  char name[100];
  int i = 0;

  while ((*resume)[index] != ',') {
    name[i] = (*resume)[index];
    i++;
    index++;
  }

  name[i] = '\0';
  printf("Name: %s\n", name);
}

void parseAddress(char **resume, int index) {
  char address[100];
  int i = 0;

  while ((*resume)[index] != 'P') {
    address[i] = (*resume)[index];
    i++;
    index++;
  }

  address[i] = '\0';
  printf("Address: %s\n", address);
}

void parsePhone(char **resume, int index) {
  char phone[20];
  int i = 0;

  while ((*resume)[index] != 'E') {
    phone[i] = (*resume)[index];
    i++;
    index++;
  }

  phone[i] = '\0';
  printf("Phone: %s\n", phone);
}

void parseEmail(char **resume, int index) {
  char email[100];
  int i = 0;

  while ((*resume)[index] != '\0') {
    email[i] = (*resume)[index];
    i++;
    index++;
  }

  email[i] = '\0';
  printf("Email: %s\n", email);
}

int main() {
  char resume[] = "John Doe, 123 Main St, Anytown, CA 12345, (123) 456-7890, john.doe@example.com";

  parseResume(&resume, 0);

  return 0;
}