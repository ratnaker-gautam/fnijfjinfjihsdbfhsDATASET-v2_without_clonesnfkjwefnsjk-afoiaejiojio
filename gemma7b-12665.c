//Gemma-7B DATASET v1.0 Category: Password management ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initialize_passwords(char **passwords, int size)
{
    for (int i = 0; i < size; i++)
    {
        passwords[i] = malloc(20);
        passwords[i][0] = '\0';
    }
}

void store_passwords(char **passwords, int size, char *new_password)
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(passwords[i], "") == 0)
        {
            strcpy(passwords[i], new_password);
            return;
        }
    }

    // If no empty slot found, expand the passwords array
    expand_passwords(passwords, size);
    store_passwords(passwords, size, new_password);
}

void expand_passwords(char **passwords, int size)
{
    char **new_passwords = malloc((size * 2) * sizeof(char *));
    for (int i = 0; i < size; i++)
    {
        new_passwords[i] = passwords[i];
    }

    free(passwords);
    passwords = new_passwords;
    size *= 2;
    initialize_passwords(passwords, size);
}

int main()
{
    char **passwords = NULL;
    int size = 0;

    // Store some passwords
    store_passwords(passwords, size, "my_strong_password");
    store_passwords(passwords, size, "another_strong_password");

    // Print stored passwords
    for (int i = 0; passwords[i] != NULL; i++)
    {
        printf("%s\n", passwords[i]);
    }

    return 0;
}