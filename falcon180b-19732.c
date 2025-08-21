//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

struct password_t {
    char password[MAX_PASSWORD_LENGTH];
    int length;
};

void generate_password(char *password, int length) {
    const char *charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                          "abcdefghijklmnopqrstuvwxyz"
                          "0123456789"
                          "!@#$%^&*()_+~`|}{[]\\:;?><,./-=";
    int charset_length = strlen(charset);
    for (int i = 0; i < length; i++) {
        password[i] = charset[rand() % charset_length];
    }
    password[length] = '\0';
}

int main() {
    struct password_t passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    char input[MAX_PASSWORD_LENGTH + 1];
    while (fgets(input, MAX_PASSWORD_LENGTH + 1, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        int length = strlen(input);
        if (length > 0 && length <= MAX_PASSWORD_LENGTH) {
            passwords[num_passwords].length = length;
            strcpy(passwords[num_passwords].password, input);
            num_passwords++;
        } else {
            printf("Invalid password length.\n");
        }
    }

    printf("Enter the desired length of the generated passwords: ");
    int desired_length;
    scanf("%d", &desired_length);

    if (desired_length > MAX_PASSWORD_LENGTH) {
        printf("Password length must be less than or equal to %d.\n", MAX_PASSWORD_LENGTH);
        return 1;
    }

    for (int i = 0; i < num_passwords; i++) {
        if (passwords[i].length == desired_length) {
            printf("Password %d: %s\n", i + 1, passwords[i].password);
        }
    }

    return 0;
}