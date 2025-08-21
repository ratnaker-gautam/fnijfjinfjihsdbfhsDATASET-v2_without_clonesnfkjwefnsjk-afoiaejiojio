//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 255

typedef struct Eggplant {
  char password[MAX_PASSWORD_LENGTH];
  int strength;
  struct Eggplant *next;
} Eggplant;

int main() {
  Eggplant *head = NULL;

  // Loop until the user enters a valid password
  while (1) {
    printf("Enter a password: ");
    char password[MAX_PASSWORD_LENGTH];
    scanf("%s", password);

    // Check if the password is strong
    int strength = check_password_strength(password);

    // Create a new eggplant
    Eggplant *new_eggplant = malloc(sizeof(Eggplant));
    new_eggplant->strength = strength;
    strcpy(new_eggplant->password, password);
    new_eggplant->next = head;
    head = new_eggplant;

    // Print the password strength
    printf("Password strength: %d\n", strength);

    // Ask the user if they want to continue
    char continue_yn;
    printf("Do you want to continue? (Y/N): ");
    scanf("%c", &continue_yn);

    // If the user does not want to continue, break out of the loop
    if (continue_yn == 'N') {
      break;
    }
  }

  // Free the eggplants
  free_eggplant_list(head);

  return 0;
}

int check_password_strength(char *password) {
  int strength = 0;

  // Check for the presence of uppercase letters
  if (strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") != NULL) {
    strength++;
  }

  // Check for the presence of lowercase letters
  if (strpbrk(password, "abcdefghijklmnopqrstuvwxyz") != NULL) {
    strength++;
  }

  // Check for the presence of numbers
  if (strpbrk(password, "0123456789") != NULL) {
    strength++;
  }

  // Check for the presence of special characters
  if (strpbrk(password, "!@#$%^&*()_+-={}[]|\\:;") != NULL) {
    strength++;
  }

  // Check for the length of the password
  if (strlen(password) >= 8) {
    strength++;
  }

  // Return the password strength
  return strength;
}

void free_eggplant_list(Eggplant *head) {
  Eggplant *current = head;
  Eggplant *next = NULL;

  while (current) {
    next = current->next;
    free(current);
    current = next;
  }
}