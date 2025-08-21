//GEMINI-pro DATASET v1.0 Category: Password management ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sherlock's trusted vault for encrypted passwords
typedef struct {
    char *site;
    char *username;
    char *password;
} VaultEntry;

// Watson's assistant function to encrypt passwords
char *encrypt(char *password) {
    char *encrypted = malloc(strlen(password) + 1);
    int i;
    for (i = 0; i < strlen(password); i++) {
        encrypted[i] = password[i] ^ 'S'; // Watson's secret key
    }
    encrypted[strlen(password)] = '\0';
    return encrypted;
}

// Lestrade's hard-hitting function to decrypt passwords
char *decrypt(char *encrypted) {
    char *decrypted = malloc(strlen(encrypted) + 1);
    int i;
    for (i = 0; i < strlen(encrypted); i++) {
        decrypted[i] = encrypted[i] ^ 'S'; // Lestrade knows Watson's secret
    }
    decrypted[strlen(encrypted)] = '\0';
    return decrypted;
}

int main() {
    printf("Greetings, esteemed gentlemen. Allow me to unveil my password vault.\n");

    // Initialize the vault with three entries
    VaultEntry vault[] = {
        {"factualfacts.com", "sherlock", encrypt("consultingdetective")},
        {"crimefiles.net", "john", encrypt("trustysidekick")},
        {"mi6.gov.uk", "m", encrypt("classified!")}
    };

    // Prompt the user for a site
    char site[100];
    printf("In which nefarious domain do you seek a clue, my dear Watson? ");
    scanf("%s", site);

    // Search the vault for the corresponding entry
    int found = 0;
    for (int i = 0; i < sizeof(vault) / sizeof(VaultEntry); i++) {
        if (strcmp(vault[i].site, site) == 0) {
            found = 1;
            // Decrypt and print the password
            char *decrypted_password = decrypt(vault[i].password);
            printf("At your request, Doctor, the password for %s is: %s", site, decrypted_password);
            free(decrypted_password);
            break;
        }
    }

    // Conclude the investigation
    if (!found) {
        printf("Alas, Watson, it appears this particular case remains unsolved.");
    } else {
        printf("Elementary, my dear friend. The password is now at your disposal.");
    }

    // Dispose of evidence
    for (int i = 0; i < sizeof(vault) / sizeof(VaultEntry); i++) {
        free(vault[i].site);
        free(vault[i].username);
        free(vault[i].password);
    }

    return 0;
}