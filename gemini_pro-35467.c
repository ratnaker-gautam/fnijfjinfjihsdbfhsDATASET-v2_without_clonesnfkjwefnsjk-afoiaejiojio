//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

typedef struct password_generator {
    char *charset;  // the character set to use for generating passwords
    int length;     // the length of the passwords to generate
    int num_passwords;  // the number of passwords to generate
} password_generator_t;

void init_password_generator(password_generator_t *pg) {
    pg->charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+";
    pg->length = 16;
    pg->num_passwords = 10;
}

void free_password_generator(password_generator_t *pg) {
    if (pg->charset) {
        free(pg->charset);
    }
}

void generate_password(password_generator_t *pg, char *password) {
    int i;

    for (i = 0; i < pg->length; i++) {
        password[i] = pg->charset[rand() % strlen(pg->charset)];
    }

    password[pg->length] = '\0';
}

int main() {
    int i;
    char password[100];

    password_generator_t pg;

    init_password_generator(&pg);

    srand(time(NULL));

    for (i = 0; i < pg.num_passwords; i++) {
        generate_password(&pg, password);
        printf("%s\n", password);
    }

    free_password_generator(&pg);

    return 0;
}