//Falcon2-11B DATASET v1.0 Category: Secure Password Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Function to generate a random password
void generate_password(char *password, int length)
{
    srand(time(NULL));
    int num_uppercase = rand() % (26 - 0 + 1) + 0;
    int num_lowercase = rand() % (26 - 0 + 1) + 0;
    int num_numbers = rand() % (10 - 0 + 1) + 0;
    int num_special = rand() % (35 - 0 + 1) + 0;

    for (int i = 0; i < length; i++) {
        char random_char;
        if (num_uppercase > 0) {
            random_char = toupper((char)rand() % 26 + 65);
            num_uppercase--;
        }
        else {
            random_char = 'A';
        }

        if (num_lowercase > 0) {
            random_char = tolower((char)rand() % 26 + 97);
            num_lowercase--;
        }
        else {
            random_char = 'a';
        }

        if (num_numbers > 0) {
            random_char = (char)rand() % 10 + 48;
            num_numbers--;
        }
        else {
            random_char = '0';
        }

        if (num_special > 0) {
            random_char = (char)rand() % 35 + 33;
            num_special--;
        }
        else {
            random_char = '!';
        }

        password[i] = random_char;
    }
}

int main()
{
    int length = 8;
    char password[length];

    generate_password(password, length);

    printf("Your secure password is: %s\n", password);

    return 0;
}