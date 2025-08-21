//GEMINI-pro DATASET v1.0 Category: Password management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 256

// Structure to store password information
typedef struct {
  char website[MAX_PASSWORD_LENGTH];
  char username[MAX_PASSWORD_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
} Password;

// Global array to store passwords
Password passwords[MAX_PASSWORDS];

// Current number of passwords stored
int num_passwords = 0;

// Function to add a new password
void add_password(char *website, char *username, char *password) {
  if (num_passwords >= MAX_PASSWORDS) {
    printf("Error: Maximum number of passwords reached.\n");
    return;
  }

  strcpy(passwords[num_passwords].website, website);
  strcpy(passwords[num_passwords].username, username);
  strcpy(passwords[num_passwords].password, password);
  num_passwords++;
}

// Function to get a password
char *get_password(char *website, char *username) {
  for (int i = 0; i < num_passwords; i++) {
    if (strcmp(passwords[i].website, website) == 0 &&
        strcmp(passwords[i].username, username) == 0) {
      return passwords[i].password;
    }
  }

  return NULL;
}

// Function to print all passwords
void print_passwords() {
  for (int i = 0; i < num_passwords; i++) {
    printf("Website: %s\n", passwords[i].website);
    printf("Username: %s\n", passwords[i].username);
    printf("Password: %s\n\n", passwords[i].password);
  }
}

// Main function
int main() {
  // Add some sample passwords
  add_password("www.google.com", "john.doe", "password123");
  add_password("www.facebook.com", "jane.doe", "password456");
  add_password("www.amazon.com", "jack.smith", "password789");

  // Get a password
  char *password = get_password("www.google.com", "john.doe");
  if (password != NULL) {
    printf("The password for www.google.com is %s\n", password);
  } else {
    printf("Password not found.\n");
  }

  // Print all passwords
  print_passwords();

  return 0;
}