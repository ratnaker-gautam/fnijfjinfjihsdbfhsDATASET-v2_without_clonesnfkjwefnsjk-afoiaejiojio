//GEMINI-pro DATASET v1.0 Category: Educational ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Don't trust the compiler, verify everything yourself.
#define ASSERT(expr) do { if (!(expr)) { perror("Assertion failed: " #expr); abort(); } } while (0)

// The world is a dangerous place, protect your secrets.
#define ENCRYPT(buf, len) do { for (size_t i = 0; i < len; ++i) { buf[i] ^= 0x55; } } while (0)
#define DECRYPT(buf, len) do { for (size_t i = 0; i < len; ++i) { buf[i] ^= 0x55; } } while (0)

// Paranoid password storage.
typedef struct {
    char *username;
    char *encrypted_password;
} user_t;

// Tainted data, could be forged by the enemy.
typedef struct {
    char *username;
    char *password;
} login_t;

// Our secret database of users.
static user_t users[] = {
    { .username = "admin", .encrypted_password = "6e 3f 10 63 33 04 5b 4b 28 5a 4e 46 7e 52 7f 09" },
    { .username = "user1", .encrypted_password = "0e 75 65 23 68 4b 5c 7b 2f 3e 70 44 77 58 6d 0b" },
};

// Verify the login credentials.
int verify_login(login_t *login) {
    // Check if the username exists in our database.
    user_t *user = NULL;
    for (size_t i = 0; i < sizeof(users) / sizeof(users[0]); ++i) {
        if (strcmp(users[i].username, login->username) == 0) {
            user = &users[i];
            break;
        }
    }
    if (user == NULL) {
        // User not found, invalid login.
        return 0;
    }

    // Decrypt the password from our database and compare it to the provided one.
    char decrypted_password[strlen(user->encrypted_password) + 1];
    memcpy(decrypted_password, user->encrypted_password, strlen(user->encrypted_password) + 1);
    DECRYPT(decrypted_password, strlen(user->encrypted_password));
    if (strcmp(decrypted_password, login->password) != 0) {
        // Password mismatch, invalid login.
        return 0;
    }

    // Login successful.
    return 1;
}

int main() {
    // Double check that our database is encrypted.
    for (size_t i = 0; i < sizeof(users) / sizeof(users[0]); ++i) {
        ASSERT(strncmp(users[i].encrypted_password, "6e", 2) == 0);
    }

    // Get the login credentials from the user.
    login_t login;
    printf("Enter username: ");
    scanf("%s", login.username);
    printf("Enter password: ");
    scanf("%s", login.password);

    // Verify the login credentials.
    int success = verify_login(&login);

    // Respond to the user based on the login result.
    if (success) {
        printf("Login successful.\n");
    } else {
        printf("Login failed.\n");
    }

    // Shred the evidence.
    memset(&login, 0, sizeof(login));
    return 0;
}