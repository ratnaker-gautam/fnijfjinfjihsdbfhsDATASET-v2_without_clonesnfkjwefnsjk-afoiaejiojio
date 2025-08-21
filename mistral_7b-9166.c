//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define NUM_CHARS 4
#define NUM_DIGITS 4
#define NUM_SPECIAL 4

const char *special_chars = "!@#$%^&*()_+-=[]{}|;:,.<>?/~`";
const char *uppercase_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lowercase_chars = "abcdefghijklmnopqrstuvwxyz";
const char *digits = "0123456789";

void randomize() {
    unsigned int seed;
    FILE *rdev;

    rdev = fopen("/dev/urandom", "r");
    fread(&seed, sizeof(seed), 1, rdev);
    fclose(rdev);
    srand(seed);
}

void generate_password(char *password) {
    int i, j;
    int num_special, num_digits, num_upper, num_lower;

    randomize();

    num_special = rand() % (NUM_CHARS / 2 + 1);
    num_digits = rand() % NUM_DIGITS + NUM_CHARS;
    num_upper = rand() % NUM_CHARS;
    num_lower = PASSWORD_LENGTH - num_special - num_digits - num_upper;

    for (i = 0; i < num_special; i++) {
        password[i] = special_chars[rand() % NUM_CHARS];
    }

    for (i = num_special; i < num_special + num_digits; i++) {
        password[i] = digits[rand() % NUM_DIGITS];
    }

    for (i = num_special + num_digits; i < PASSWORD_LENGTH; i++) {
        password[i] = (i < num_lower) ? lowercase_chars[rand() % NUM_CHARS] :
                     (i >= num_special + num_digits && i < num_special + num_digits + num_upper) ?
                     uppercase_chars[rand() % NUM_CHARS] : special_chars[rand() % NUM_CHARS];
    }

    password[PASSWORD_LENGTH] = '\0';
}

int main() {
    char password[PASSWORD_LENGTH + 1];

    generate_password(password);
    printf("Generated Password: %s\n", password);

    return 0;
}