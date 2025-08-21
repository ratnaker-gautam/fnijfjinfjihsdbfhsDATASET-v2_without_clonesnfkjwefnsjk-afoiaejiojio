//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_LEN 10
#define MAX_LEN 20

const char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
const char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char digits[] = "0123456789";
const char symbols[] = "!@#$%^&*()_+-={}[]|\\:;\"'<>,.?/~`";

void generate_password(char *password, size_t len) {
    size_t i, j;
    if (len < MIN_LEN || len > MAX_LEN) {
        fprintf(stderr, "Invalid password length\n");
        password[0] = '\0';
        return;
    }

    srand(time(NULL));

    for (i = 0; i < len; ++i) {
        int random_char_type = rand() % 4;
        switch (random_char_type) {
            case 0:
                password[i] = lowercase[rand() % (sizeof(lowercase) - 1)];
                break;
            case 1:
                password[i] = uppercase[rand() % (sizeof(uppercase) - 1)];
                break;
            case 2:
                password[i] = digits[rand() % (sizeof(digits) - 1)];
                break;
            case 3:
                password[i] = symbols[rand() % (sizeof(symbols) - 1)];
                break;
        }
    }

    password[len] = '\0';
}

int main() {
    char password[MAX_LEN + 1];
    size_t password_len = MIN_LEN + (rand() % (MAX_LEN - MIN_LEN + 1));

    generate_password(password, password_len);

    printf("Generated password: %s\n", password);

    return 0;
}