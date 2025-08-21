//Gemma-7B DATASET v1.0 Category: System administration ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 1024

int main()
{
    char cmd[MAX_CMD_LEN];

    printf("C System Admin Command Line Interface\n");
    printf("Type 'help' for a list of commands:\n");

    while (1)
    {
        printf("$ ");
        fgets(cmd, MAX_CMD_LEN, stdin);

        if (strcmp(cmd, "help") == 0)
        {
            printf("Available commands:\n");
            printf("help\n");
            printf("shutdown\n");
            printf("restart\n");
            printf("passwd\n");
            printf("useradd\n");
            printf("userdel\n");
            printf("usermod\n");
        }
        else if (strcmp(cmd, "shutdown") == 0)
        {
            printf("Shutting down...");
            system("shutdown -h now");
        }
        else if (strcmp(cmd, "restart") == 0)
        {
            printf("Restarting...");
            system("shutdown -r now");
        }
        else if (strcmp(cmd, "passwd") == 0)
        {
            printf("Enter new password:");
            char new_passwd[MAX_CMD_LEN];
            fgets(new_passwd, MAX_CMD_LEN, stdin);
            system("passwd");
        }
        else if (strcmp(cmd, "useradd") == 0)
        {
            printf("Enter user name:");
            char user_name[MAX_CMD_LEN];
            fgets(user_name, MAX_CMD_LEN, stdin);
            system("useradd -m $user_name");
        }
        else if (strcmp(cmd, "userdel") == 0)
        {
            printf("Enter user name:");
            char user_name[MAX_CMD_LEN];
            fgets(user_name, MAX_CMD_LEN, stdin);
            system("userdel $user_name");
        }
        else if (strcmp(cmd, "usermod") == 0)
        {
            printf("Enter user name:");
            char user_name[MAX_CMD_LEN];
            fgets(user_name, MAX_CMD_LEN, stdin);
            printf("Enter new password:");
            char new_passwd[MAX_CMD_LEN];
            fgets(new_passwd, MAX_CMD_LEN, stdin);
            system("usermod -p $new_passwd $user_name");
        }
        else
        {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}