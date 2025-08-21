//GEMINI-pro DATASET v1.0 Category: Password management ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

typedef struct {
  char *label;
  char *password;
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *label, char *password) {
  if (num_passwords >= MAX_PASSWORDS) {
    printf("Error: Too many passwords stored.\n");
    return;
  }

  passwords[num_passwords].label = strdup(label);
  passwords[num_passwords].password = strdup(password);
  num_passwords++;
}

void remove_password(char *label) {
  int i;

  for (i = 0; i < num_passwords; i++) {
    if (strcmp(passwords[i].label, label) == 0) {
      free(passwords[i].label);
      free(passwords[i].password);
      passwords[i] = passwords[num_passwords - 1];
      num_passwords--;
      return;
    }
  }

  printf("Error: Password not found.\n");
}

void list_passwords() {
  int i;

  for (i = 0; i < num_passwords; i++) {
    printf("%s: %s\n", passwords[i].label, passwords[i].password);
  }
}

char *generate_password(int length) {
  char *password;
  int i;

  password = malloc(length + 1);
  if (password == NULL) {
    printf("Error: Out of memory.\n");
    return NULL;
  }

  srand(time(NULL));
  for (i = 0; i < length; i++) {
    password[i] = (rand() % 94) + 33;
  }
  password[length] = '\0';

  return password;
}

int main() {
  char input[100];
  char label[100];
  char password[100];
  int choice;

  do {
    printf("\nPassword Manager\n");
    printf("---------------\n");
    printf("1. Add password\n");
    printf("2. Remove password\n");
    printf("3. List passwords\n");
    printf("4. Generate password\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    fgets(input, sizeof(input), stdin);
    choice = atoi(input);

    switch (choice) {
      case 1:
        printf("Enter label: ");
        fgets(label, sizeof(label), stdin);
        printf("Enter password: ");
        fgets(password, sizeof(password), stdin);
        add_password(label, password);
        break;
      case 2:
        printf("Enter label: ");
        fgets(label, sizeof(label), stdin);
        remove_password(label);
        break;
      case 3:
        list_passwords();
        break;
      case 4:
        int length;
        printf("Enter password length: ");
        fgets(input, sizeof(input), stdin);
        length = atoi(input);
        if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
          printf("Error: Password length must be between %d and %d.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        } else {
          char *generated_password = generate_password(length);
          printf("Generated password: %s\n", generated_password);
          free(generated_password);
        }
        break;
      case 5:
        break;
      default:
        printf("Error: Invalid choice.\n");
    }
  } while (choice != 5);

  return 0;
}