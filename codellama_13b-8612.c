//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: genius
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  #define MAX_ROWS 100
  #define MAX_COLS 10

  typedef struct {
    int id;
    char name[20];
    char email[30];
  } User;

  User users[MAX_ROWS];

  int main() {
    int i, j;
    char command[100];

    for (i = 0; i < MAX_ROWS; i++) {
      users[i].id = i;
      strcpy(users[i].name, "");
      strcpy(users[i].email, "");
    }

    while (1) {
      printf("Enter command: ");
      scanf("%s", command);

      if (strcmp(command, "exit") == 0) {
        break;
      } else if (strcmp(command, "add") == 0) {
        int id;
        char name[20], email[30];

        printf("Enter id: ");
        scanf("%d", &id);
        printf("Enter name: ");
        scanf("%s", name);
        printf("Enter email: ");
        scanf("%s", email);

        for (i = 0; i < MAX_ROWS; i++) {
          if (users[i].id == id) {
            strcpy(users[i].name, name);
            strcpy(users[i].email, email);
            break;
          }
        }
      } else if (strcmp(command, "delete") == 0) {
        int id;

        printf("Enter id: ");
        scanf("%d", &id);

        for (i = 0; i < MAX_ROWS; i++) {
          if (users[i].id == id) {
            users[i].id = 0;
            strcpy(users[i].name, "");
            strcpy(users[i].email, "");
            break;
          }
        }
      } else if (strcmp(command, "list") == 0) {
        printf("Users:\n");
        for (i = 0; i < MAX_ROWS; i++) {
          if (users[i].id != 0) {
            printf("  %d: %s <%s>\n", users[i].id, users[i].name, users[i].email);
          }
        }
      } else {
        printf("Invalid command.\n");
      }
    }

    return 0;
  }