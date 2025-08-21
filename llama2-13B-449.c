//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random password
void generate_password(char *password) {
    int i, j;
    for (i = 0; i < 10; i++) {
        // Generate a random character
        j = rand() % 97 + 32; // 32 is the ASCII code for space
        password[i] = j;
    }
    password[10] = '\0';
}

// Function to check if two passwords are equal
int compare_passwords(const char *password1, const char *password2) {
    int i;
    for (i = 0; i < 10; i++) {
        if (password1[i] != password2[i]) {
            break;
        }
    }
    return i;
}

int main() {
    char password1[11];
    char password2[11];
    int result;

    // Generate a random password
    generate_password(password1);

    // Prompt the user to enter a password
    printf("Enter a password: ");
    fgets(password2, 11, stdin);

    // Check if the passwords are equal
    result = compare_passwords(password1, password2);

    // Print the result
    if (result == 10) {
        printf("The passwords are equal.\n");
    } else {
        printf("The passwords are not equal.\n");
    }

    return 0;
}