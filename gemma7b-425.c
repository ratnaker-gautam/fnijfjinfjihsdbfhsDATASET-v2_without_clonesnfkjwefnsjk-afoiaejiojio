//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 255

typedef struct Person {
  char name[MAX_NAME_LEN];
  int age;
  struct Person* next;
} Person;

int main() {

  // Create a linked list of people
  Person* head = NULL;

  // Read the resume file
  FILE* file = fopen("resume.txt", "r");
  if (file == NULL) {
    return 1;
  }

  // Parse the resume line by line
  char line[MAX_NAME_LEN];
  while (fgets(line, MAX_NAME_LEN, file) != NULL) {
    // Extract the person's name and age
    char* name = strstr(line, "Name:");
    char* age_str = strstr(line, "Age:");

    // If the person's name and age are found, create a new person node
    if (name && age_str) {
      Person* new_person = malloc(sizeof(Person));
      strcpy(new_person->name, name + 5);
      new_person->age = atoi(age_str + 5);

      // Add the new person node to the linked list
      if (head == NULL) {
        head = new_person;
      } else {
        new_person->next = head;
        head = new_person;
      }
    }
  }

  // Print the list of people
  Person* current = head;
  while (current) {
    printf("%s is %d years old.\n", current->name, current->age);
    current = current->next;
  }

  // Close the resume file
  fclose(file);

  return 0;
}