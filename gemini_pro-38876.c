//GEMINI-pro DATASET v1.0 Category: Password management ; Style: enthusiastic
// Hooray! Password Management made fun!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our secret stash of passwords
typedef struct _passwordVault {
    char website[100];
    char username[50];
    char password[50];
} passwordVault;

// Let's be generous and store up to 100 passwords!
#define MAX_PASSWORDS 100

// Our global vault, ready to protect your precious secrets
static passwordVault vault[MAX_PASSWORDS];
static int numPasswords = 0;

// The mighty password generator!
char* generatePassword(int length) {
    // We'll create a pool of potential characters to choose from
    char pool[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!@#$%^&*()";
    int poolSize = strlen(pool);

    // Our new password will be stored here
    char* newPassword = malloc(length + 1);
    newPassword[length] = '\0';

    // Let's get random!
    for (int i = 0; i < length; i++) {
        newPassword[i] = pool[rand() % poolSize];
    }

    return newPassword;
}

// Adding a password to our vault is a breeze!
void addPassword(char* website, char* username, char* password) {
    // Let's make sure we have room for one more password
    if (numPasswords == MAX_PASSWORDS) {
        printf("Oops! Our vault is full. Can't add any more passwords. :( \n");
        return;
    }

    // Store the new password in our vault
    strcpy(vault[numPasswords].website, website);
    strcpy(vault[numPasswords].username, username);
    strcpy(vault[numPasswords].password, password);
    numPasswords++;

    printf("Password successfully added to your vault! You're one step closer to password paradise. ;) \n");
}

// Need to find a password? We got you covered!
void searchPassword(char* website) {
    // Loop through our vault and see if we can find the password
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(vault[i].website, website) == 0) {
            // Eureka! We found it!
            printf("Your password for %s is: %s\n", vault[i].website, vault[i].password);
            return;
        }
    }

    // Oh noes! Password not found.
    printf("Sorry, we couldn't find a password for %s in your vault. :( \n", website);
}

// Time to clean up and safeguard your secrets!
void destroyVault() {
    // Let's wipe out all the passwords from memory
    for (int i = 0; i < numPasswords; i++) {
        memset(vault[i].website, 0, 100);
        memset(vault[i].username, 0, 50);
        memset(vault[i].password, 0, 50);
    }

    numPasswords = 0;

    printf("Your vault has been securely destroyed. Rest assured, your secrets are safe with us! \n");
}

int main() {
    // Let's start by generating a strong password
    char* newPassword = generatePassword(16);
    printf("Your new password is: %s\n", newPassword);

    // Now, let's add a few passwords to our vault
    addPassword("Amazon", "johndoe", "superSecret123");
    addPassword("Facebook", "janedoe", "12345password");
    addPassword("Google", "johndoe123", "password123");

    // Time to search for a password
    searchPassword("Google");

    // And finally, let's destroy our vault when we're done
    destroyVault();

    return 0;
}