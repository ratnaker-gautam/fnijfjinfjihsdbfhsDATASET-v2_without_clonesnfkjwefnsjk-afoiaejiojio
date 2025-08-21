//Gemma-7B DATASET v1.0 Category: Password management ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password
{
    char name[20];
    char password[20];
    int used;
} Password;

Password passwords[MAX_PASSWORDS];

void generate_passwords()
{
    for (int i = 0; i < MAX_PASSWORDS; i++)
    {
        passwords[i].used = 0;
        passwords[i].name[0] = '\0';
        passwords[i].password[0] = '\0';
    }
}

void add_password(char *name, char *password)
{
    for (int i = 0; i < MAX_PASSWORDS; i++)
    {
        if (passwords[i].used == 0)
        {
            strcpy(passwords[i].name, name);
            strcpy(passwords[i].password, password);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: No more passwords can be added.\n");
}

void list_passwords()
{
    for (int i = 0; i < MAX_PASSWORDS; i++)
    {
        if (passwords[i].used)
        {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

int main()
{
    generate_passwords();

    add_password("John Doe", "Secret123!");
    add_password("Jane Doe", "StrongPaswd!");
    add_password("Bob Smith", "WeakPasswd!");

    list_passwords();

    return 0;
}