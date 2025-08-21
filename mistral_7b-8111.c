//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define CHAR_SET_SIZE 4
#define DIGITS_START 0
#define UPPER_CASE_START 65
#define LOWER_CASE_START 97

void generatePassword(char* password) {
    int passwordLength = PASSWORD_LENGTH;
    int charSetSize = CHAR_SET_SIZE;
    int i;
    int randCharType;
    int randDigit;
    int randUpperCase;
    int randLowerCase;

    srand(time(NULL));

    for(i = 0; i < passwordLength; i++) {
        randCharType = rand() % charSetSize;

        switch(randCharType) {
            case DIGITS_START:
                randDigit = rand() % 10;
                password[i] = randDigit + '0';
                break;
            case UPPER_CASE_START:
                randUpperCase = rand() % 26;
                password[i] = (char)(randUpperCase + UPPER_CASE_START);
                break;
            case LOWER_CASE_START:
                randLowerCase = rand() % 26;
                password[i] = (char)(randLowerCase + LOWER_CASE_START);
                break;
        }
    }

    password[passwordLength] = '\0';
}

int main() {
    char password[PASSWORD_LENGTH + 1];

    generatePassword(password);

    printf("Generated Password: %s\n", password);

    return 0;
}