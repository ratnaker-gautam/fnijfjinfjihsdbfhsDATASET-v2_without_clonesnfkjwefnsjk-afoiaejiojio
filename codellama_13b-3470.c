//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: brave
// Brave mailing list manager
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the mailing list struct
struct mailing_list {
  char name[50];
  char email[100];
};

// Define the mailing list array
struct mailing_list mailing_list[100];

// Define the number of elements in the mailing list array
int num_elements = 0;

// Define the function to add an email to the mailing list
void add_email(char* name, char* email) {
  // Check if the name and email are valid
  if (name == NULL || email == NULL) {
    printf("Error: Invalid name or email\n");
    return;
  }

  // Check if the mailing list is full
  if (num_elements == 100) {
    printf("Error: Mailing list is full\n");
    return;
  }

  // Add the email to the mailing list
  strcpy(mailing_list[num_elements].name, name);
  strcpy(mailing_list[num_elements].email, email);
  num_elements++;
}

// Define the function to remove an email from the mailing list
void remove_email(char* name, char* email) {
  // Check if the name and email are valid
  if (name == NULL || email == NULL) {
    printf("Error: Invalid name or email\n");
    return;
  }

  // Check if the email is in the mailing list
  int found = 0;
  for (int i = 0; i < num_elements; i++) {
    if (strcmp(mailing_list[i].name, name) == 0 && strcmp(mailing_list[i].email, email) == 0) {
      found = 1;
      break;
    }
  }

  // If the email is not in the mailing list, return
  if (!found) {
    printf("Error: Email not found in mailing list\n");
    return;
  }

  // Remove the email from the mailing list
  for (int i = 0; i < num_elements; i++) {
    if (strcmp(mailing_list[i].name, name) == 0 && strcmp(mailing_list[i].email, email) == 0) {
      for (int j = i; j < num_elements - 1; j++) {
        mailing_list[j] = mailing_list[j + 1];
      }
      num_elements--;
      break;
    }
  }
}

// Define the function to print the mailing list
void print_mailing_list() {
  printf("Mailing list:\n");
  for (int i = 0; i < num_elements; i++) {
    printf("%s <%s>\n", mailing_list[i].name, mailing_list[i].email);
  }
}

// Define the function to clear the mailing list
void clear_mailing_list() {
  num_elements = 0;
}

// Define the main function
int main() {
  // Add some emails to the mailing list
  add_email("John Doe", "johndoe@example.com");
  add_email("Jane Doe", "janedoe@example.com");
  add_email("John Smith", "johnsmith@example.com");
  add_email("Jane Smith", "janesmith@example.com");

  // Print the mailing list
  print_mailing_list();

  // Remove an email from the mailing list
  remove_email("John Doe", "johndoe@example.com");

  // Print the mailing list again
  print_mailing_list();

  // Clear the mailing list
  clear_mailing_list();

  // Print the mailing list again
  print_mailing_list();

  return 0;
}