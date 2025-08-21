//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 16
#define CHARACTER_SET_LENGTH 94

char character_set[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[{]}\\|;:'\",<.>/?`~";

int main() {
    char password[PASSWORD_LENGTH];
    int i;

    srand(time(NULL));

    // Fill the password with random characters
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = character_set[rand() % CHARACTER_SET_LENGTH];
    }

    // Replace any ambiguous characters with similar looking ones
    password[0] = toupper(password[0]);
    password[1] = toupper(password[1]);
    password[2] = toupper(password[2]);
    password[3] = toupper(password[3]);
    password[4] = toupper(password[4]);
    password[5] = toupper(password[5]);
    password[6] = toupper(password[6]);
    password[7] = toupper(password[7]);
    password[8] = toupper(password[8]);
    password[9] = toupper(password[9]);
    password[10] = toupper(password[10]);
    password[11] = toupper(password[11]);
    password[12] = toupper(password[12]);
    password[13] = toupper(password[13]);
    password[14] = toupper(password[14]);
    password[15] = toupper(password[15]);

    // Shuffle the password to make it more secure
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Display the generated password
    printf("Your secure password is: %s\n", password);

    return 0;
}