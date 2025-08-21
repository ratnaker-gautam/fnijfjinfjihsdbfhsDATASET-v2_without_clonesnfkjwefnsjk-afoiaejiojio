//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: invasive
// Password Management Invasion

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Global variables
char passwords[MAX_PASSWORDS][50];
int attempts[MAX_PASSWORDS];

// Function prototypes
void initialize_passwords(void);
void set_password(int index, char *password);
void check_password(int index);
void login(void);

// Main function
int main(void)
{
    // Initialize passwords and attempts
    initialize_passwords();

    // Login loop
    while (1)
    {
        // Print login prompt
        printf("Welcome to the Password Management Invasion!\n");

        // Get user input and check password
        char password[50];
        printf("Enter your password: ");
        fgets(password, 50, stdin);
        check_password(0);

        // If password is correct, login
        if (attempts[0] == 0)
        {
            printf("Welcome, %s! You have successfully logged in.\n", passwords[0]);
            break;
        }

        // If password is incorrect, display error message
        else
        {
            printf("Incorrect password! You have %d remaining attempts.\n", MAX_ATTEMPTS - attempts[0]);
            attempts[0]++;
        }
    }

    // If all attempts are exhausted, display error message
    if (attempts[0] == MAX_ATTEMPTS)
    {
        printf("All attempts exhausted! You have been locked out.\n");
    }

    // End of program
    return 0;
}

// Function to initialize passwords and attempts
void initialize_passwords(void)
{
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++)
    {
        passwords[i][0] = '\0';
        attempts[i] = 0;
    }
}

// Function to set a password
void set_password(int index, char *password)
{
    strcpy(passwords[index], password);
}

// Function to check a password
void check_password(int index)
{
    int i = 0;

    // Check if password is correct
    if (strcmp(passwords[index], passwords[0]) == 0)
    {
        // Password is correct, decrease attempts
        attempts[index]--;
    }
    else
    {
        // Password is incorrect, increase attempts
        attempts[index]++;
    }
}

// Function to login
void login(void)
{
    int i;

    // Loop through all passwords
    for (i = 0; i < MAX_PASSWORDS; i++)
    {
        // Check if password is correct
        check_password(i);

        // If password is correct, break loop
        if (attempts[i] == 0)
        {
            break;
        }
    }
}