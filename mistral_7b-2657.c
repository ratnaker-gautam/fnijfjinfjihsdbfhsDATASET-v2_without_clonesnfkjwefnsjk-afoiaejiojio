//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
  char *password = "12345678"; // Change me!
  char input[100];
  char cmd[128];
  int len;

  printf("\n*************************************************\n");
  printf("*                                               *\n");
  printf("* Welcome to the Quirky System Administrator!      *\n");
  printf("*                                               *\n");
  printf("* Please enter your password:                     *\n");
  printf("*                                               *\n");
  printf("*************************************************\n");

  fgets(input, sizeof(input), stdin);
  len = strlen(input);

  if (len > 0 && strcmp(input, password) == 0) {
    printf("\nPassword correct! You are now logged in.\n");

    while (1) {
      printf("\nWhat would you like to do?\n");
      printf("1. List all users\n");
      printf("2. Add a new user\n");
      printf("3. Delete a user\n");
      printf("4. Change user password\n");
      printf("5. Restart the system\n");
      printf("6. Exit\n");
      printf("Your choice: ");

      fgets(input, sizeof(input), stdin);
      len = strlen(input);

      if (len > 0) {
        sscanf(input, "%s", cmd);

        switch(cmd[0]) {
          case '1':
            system("cat /etc/passwd");
            break;

          case '2':
            printf("Enter new user name: ");
            fgets(input, sizeof(input), stdin);
            len = strlen(input);
            input[len - 1] = '\0'; // Remove newline character

            printf("Enter new user password: ");
            fgets(input, sizeof(input), stdin);
            len = strlen(input);
            input[len - 1] = '\0'; // Remove newline character

            system(sprintf("useradd -m %s -p %s", input, input));
            printf("New user %s created!\n", input);
            break;

          case '3':
            printf("Enter user name to delete: ");
            fgets(input, sizeof(input), stdin);
            len = strlen(input);
            input[len - 1] = '\0'; // Remove newline character

            system(sprintf("userdel %s", input));
            printf("User %s deleted!\n", input);
            break;

          case '4':
            printf("Enter user name to change password: ");
            fgets(input, sizeof(input), stdin);
            len = strlen(input);
            input[len - 1] = '\0'; // Remove newline character

            printf("Enter new password: ");
            fgets(input, sizeof(input), stdin);
            len = strlen(input);
            input[len - 1] = '\0'; // Remove newline character

            system(sprintf("usermod -p %s %s", input, input));
            printf("User password for %s changed!\n", input);
            break;

          case '5':
            system("reboot");
            break;

          case '6':
            printf("Goodbye!\n");
            exit(0);
            break;

          default:
            printf("Invalid choice. Please try again.\n");
            break;
        }
      }
    }
  } else {
    printf("\nPassword incorrect! Exiting...\n");
    exit(1);
  }
}