//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define HASH_TABLE_SIZE 1000

// Structure to store passwords and their hashes
typedef struct {
    char *password;
    char *hash;
} password_t;

// Function to generate a hash for a password
void generate_hash(char *password, char *hash) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        hash[i] = password[i] + 3;
    }
}

// Function to check if a password is valid
int check_password(char *password, char *hash) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (password[i] != hash[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to store a password and its hash in a table
void store_password(password_t *table, char *password) {
    int i;
    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        if (table[i].password == NULL) {
            table[i].password = password;
            generate_hash(password, table[i].hash);
            break;
        }
    }
}

// Function to retrieve a password and its hash from a table
password_t *retrieve_password(char *password, password_t *table) {
    int i;
    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        if (check_password(password, table[i].hash)) {
            return &table[i];
        }
    }
    return NULL;
}

int main() {
    password_t table[HASH_TABLE_SIZE];
    char password[PASSWORD_MAX_LENGTH];
    char hash[PASSWORD_MAX_LENGTH];

    // Initialize the table with random passwords and hashes
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        generate_random_password(password, PASSWORD_MAX_LENGTH);
        generate_hash(password, hash);
        store_password(&table[i], password);
    }

    // Test the password management functions
    printf("Testing password management functions...\n");

    // Test storing a password and its hash
    store_password(&table[0], "test123");
    printf("Stored password: %s\n", table[0].password);
    printf("Stored hash: %s\n", table[0].hash);

    // Test retrieving a password and its hash
    password_t *ret = retrieve_password("test123", table);
    printf("Retrieved password: %s\n", ret->password);
    printf("Retrieved hash: %s\n", ret->hash);

    // Test checking if a password is valid
    int valid = check_password("test123", table[0].hash);
    printf("Password valid: %d\n", valid);

    // Test generating a new password and its hash
    generate_random_password(password, PASSWORD_MAX_LENGTH);
    generate_hash(password, hash);
    store_password(&table[0], password);

    // Test retrieving the new password and its hash
    ret = retrieve_password("test123", table);
    printf("New retrieved password: %s\n", ret->password);
    printf("New retrieved hash: %s\n", ret->hash);

    return 0;
}

// Generate a random password and store it in the table
void generate_random_password(char *password, int length) {
    int i;
    for (i = 0; i < length; i++) {
        password[i] = 'a' + (rand() % 26);
    }
}