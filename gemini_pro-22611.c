//GEMINI-pro DATASET v1.0 Category: Password management ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define some global variables to store our passwords
char *passwords[100];
int numPasswords = 0;

// Define a function to add a new password to our list
void addPassword(char *password) {
  // Make sure we don't exceed our maximum number of passwords
  if (numPasswords >= 100) {
    printf("Sorry, you've reached the maximum number of passwords allowed.\n");
    return;
  }

  // Allocate memory for the new password
  passwords[numPasswords] = malloc(strlen(password) + 1);

  // Copy the password into our list
  strcpy(passwords[numPasswords], password);

  // Increment the number of passwords stored
  numPasswords++;

  // Let the user know we've added the password
  printf("Password added successfully!\n");
}

// Define a function to retrieve a password from our list
char *getPassword(int index) {
  // Make sure the index is valid
  if (index < 0 || index >= numPasswords) {
    printf("Sorry, that password index is invalid.\n");
    return NULL;
  }

  // Return the password at the specified index
  return passwords[index];
}

// Define a function to delete a password from our list
void deletePassword(int index) {
  // Make sure the index is valid
  if (index < 0 || index >= numPasswords) {
    printf("Sorry, that password index is invalid.\n");
    return;
  }

  // Free the memory associated with the password
  free(passwords[index]);

  // Shift all the passwords after the deleted password down one index
  for (int i = index; i < numPasswords - 1; i++) {
    passwords[i] = passwords[i + 1];
  }

  // Decrement the number of passwords stored
  numPasswords--;

  // Let the user know we've deleted the password
  printf("Password deleted successfully!\n");
}

// Define a function to print all the passwords in our list
void printPasswords() {
  // Loop through all the passwords and print them
  for (int i = 0; i < numPasswords; i++) {
    printf("Password %d: %s\n", i, passwords[i]);
  }
}

// Define the main function
int main() {
  // Welcome the user to our password manager
  printf("Welcome to your password manager!\n");

  // Get the user's input
  int choice;
  do {
    printf("What would you like to do?\n");
    printf("1. Add a password\n");
    printf("2. Get a password\n");
    printf("3. Delete a password\n");
    printf("4. Print all passwords\n");
    printf("5. Quit\n");
    scanf("%d", &choice);

    // Call the appropriate function based on the user's choice
    switch (choice) {
      case 1:
        // Get the new password from the user
        char newPassword[100];
        printf("Enter the new password: ");
        scanf("%s", newPassword);

        // Add the new password to our list
        addPassword(newPassword);
        break;
      case 2:
        // Get the index of the password to retrieve
        int index;
        printf("Enter the index of the password to retrieve: ");
        scanf("%d", &index);

        // Get the password from our list
        char *password = getPassword(index);

        // Print the password
        if (password != NULL) {
          printf("Password: %s\n", password);
        }
        break;
      case 3:
        // Get the index of the password to delete
        int deleteIndex;
        printf("Enter the index of the password to delete: ");
        scanf("%d", &deleteIndex);

        // Delete the password from our list
        deletePassword(deleteIndex);
        break;
      case 4:
        // Print all the passwords in our list
        printPasswords();
        break;
      case 5:
        // Quit the program
        printf("Goodbye!\n");
        break;
      default:
        // Invalid choice
        printf("Invalid choice. Please enter a number between 1 and 5.\n");
        break;
    }
  } while (choice != 5);

  // Free the memory associated with all the passwords
  for (int i = 0; i < numPasswords; i++) {
    free(passwords[i]);
  }

  return 0;
}