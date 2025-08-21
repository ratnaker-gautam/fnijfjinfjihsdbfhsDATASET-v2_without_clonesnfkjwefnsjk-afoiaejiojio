//Gemma-7B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password
{
    char *name;
    char *password;
    int used;
} Password;

int main()
{
    Password passwords[MAX_PASSWORDS];

    for (int i = 0; i < MAX_PASSWORDS; i++)
    {
        passwords[i].name = malloc(20);
        passwords[i].password = malloc(20);
        passwords[i].used = 0;
    }

    int current_password = 0;

    while (1)
    {
        printf("Enter a command (add/list/delete/quit): ");
        char command[20];
        scanf("%s", command);

        if (strcmp(command, "add") == 0)
        {
            printf("Enter a name: ");
            char name[20];
            scanf("%s", name);

            printf("Enter a password: ");
            char password[20];
            scanf("%s", password);

            passwords[current_password].name = strdup(name);
            passwords[current_password].password = strdup(password);
            passwords[current_password].used = 1;
            current_password++;
        }

        else if (strcmp(command, "list") == 0)
        {
            for (int i = 0; i < current_password; i++)
            {
                if (passwords[i].used)
                {
                    printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
                }
            }
        }

        else if (strcmp(command, "delete") == 0)
        {
            printf("Enter the name of the password to delete: ");
            char name[20];
            scanf("%s", name);

            for (int i = 0; i < current_password; i++)
            {
                if (strcmp(passwords[i].name, name) == 0)
                {
                    passwords[i].used = 0;
                    free(passwords[i].name);
                    free(passwords[i].password);
                }
            }
        }

        else if (strcmp(command, "quit") == 0)
        {
            break;
        }

        else
        {
            printf("Invalid command.\n");
        }
    }

    for (int i = 0; i < MAX_PASSWORDS; i++)
    {
        free(passwords[i].name);
        free(passwords[i].password);
    }

    return 0;
}