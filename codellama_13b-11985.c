//Code Llama-13B DATASET v1.0 Category: Firewall ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 10
#define MAX_PASSWORD_LEN 16

typedef struct {
  char username[MAX_USERS][MAX_PASSWORD_LEN];
  char password[MAX_USERS][MAX_PASSWORD_LEN];
  int user_count;
} UserDatabase;

void print_welcome_message() {
  printf("Welcome to the medieval castle!\n");
  printf("You must enter the correct password to proceed.\n");
}

void print_login_prompt() {
  printf("Enter your username: ");
}

void print_password_prompt() {
  printf("Enter your password: ");
}

void print_login_success_message() {
  printf("Login successful! You may now enter the castle.\n");
}

void print_login_failure_message() {
  printf("Incorrect username or password. Try again.\n");
}

int is_valid_user(UserDatabase *db, char *username, char *password) {
  for (int i = 0; i < db->user_count; i++) {
    if (strcmp(db->username[i], username) == 0 && strcmp(db->password[i], password) == 0) {
      return 1;
    }
  }
  return 0;
}

int main() {
  UserDatabase db;
  char username[MAX_PASSWORD_LEN];
  char password[MAX_PASSWORD_LEN];

  db.user_count = 3;
  strcpy(db.username[0], "king");
  strcpy(db.password[0], "password");
  strcpy(db.username[1], "queen");
  strcpy(db.password[1], "password");
  strcpy(db.username[2], "prince");
  strcpy(db.password[2], "password");

  print_welcome_message();

  while (1) {
    print_login_prompt();
    scanf("%s", username);
    print_password_prompt();
    scanf("%s", password);

    if (is_valid_user(&db, username, password)) {
      print_login_success_message();
      break;
    } else {
      print_login_failure_message();
    }
  }

  return 0;
}