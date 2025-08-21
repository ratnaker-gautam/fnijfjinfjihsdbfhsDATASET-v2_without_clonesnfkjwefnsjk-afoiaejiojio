//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000
#define MIN_PASSWORD_LENGTH 8
#define MIN_UPPERCASE_CHARACTERS 1
#define MIN_LOWERCASE_CHARACTERS 1
#define MIN_NUMERIC_CHARACTERS 1
#define MIN_SPECIAL_CHARACTERS 1
#define MIN_WEAK_PASSWORD 2
#define MIN_MEDIUM_PASSWORD 3
#define MIN_STRONG_PASSWORD 4

// Function to check if the password contains any of the common words and phrases in the dictionary
int is_word_in_password(char* password, char* dictionary[], int dictionary_size)
{
    int i;
    for (i = 0; i < dictionary_size; i++) {
        if (strstr(password, dictionary[i])!= NULL) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the password meets the criteria for a strong password
int is_password_strong(char* password, int length, int upper_case, int lower_case, int numeric, int special)
{
    if (length >= MIN_PASSWORD_LENGTH &&
        upper_case >= MIN_UPPERCASE_CHARACTERS &&
        lower_case >= MIN_LOWERCASE_CHARACTERS &&
        numeric >= MIN_NUMERIC_CHARACTERS &&
        special >= MIN_SPECIAL_CHARACTERS)
    {
        return 1;
    }
    return 0;
}

// Function to check if the password meets the criteria for a medium password
int is_password_medium(char* password, int length, int upper_case, int lower_case, int numeric, int special)
{
    if (length >= MIN_PASSWORD_LENGTH &&
        upper_case >= MIN_UPPERCASE_CHARACTERS &&
        lower_case >= MIN_LOWERCASE_CHARACTERS &&
        numeric >= MIN_NUMERIC_CHARACTERS &&
        special >= MIN_SPECIAL_CHARACTERS - 1)
    {
        return 1;
    }
    return 0;
}

// Function to check if the password meets the criteria for a weak password
int is_password_weak(char* password, int length, int upper_case, int lower_case, int numeric, int special)
{
    if (length >= MIN_PASSWORD_LENGTH &&
        upper_case >= MIN_UPPERCASE_CHARACTERS &&
        lower_case >= MIN_LOWERCASE_CHARACTERS &&
        numeric >= MIN_NUMERIC_CHARACTERS &&
        special >= MIN_SPECIAL_CHARACTERS - 1)
    {
        return 1;
    }
    return 0;
}

// Function to print the strength of the password
void print_password_strength(char* password, int length, int upper_case, int lower_case, int numeric, int special)
{
    if (is_password_strong(password, length, upper_case, lower_case, numeric, special)) {
        printf("Strong Password\n");
    } else if (is_password_medium(password, length, upper_case, lower_case, numeric, special)) {
        printf("Medium Password\n");
    } else if (is_password_weak(password, length, upper_case, lower_case, numeric, special)) {
        printf("Weak Password\n");
    }
}

int main()
{
    char dictionary[MAX_DICTIONARY_SIZE][MAX_PASSWORD_LENGTH] = { "hello", "world", "12345", "password", "letmein", "admin", "qwerty", "abc123", "123456", "monkey", "trustno1" };
    int dictionary_size = sizeof(dictionary) / sizeof(dictionary[0]);

    char password[MAX_PASSWORD_LENGTH];
    printf("Enter password: ");
    scanf("%s", password);

    int length = strlen(password);
    int upper_case = 0;
    int lower_case = 0;
    int numeric = 0;
    int special = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (isupper(c)) {
            upper_case++;
        } else if (islower(c)) {
            lower_case++;
        } else if (isdigit(c)) {
            numeric++;
        } else if (isalpha(c) && isdigit(c) && ispunct(c)) {
            special++;
        }
    }

    if (is_word_in_password(password, dictionary, dictionary_size)) {
        printf("Weak Password\n");
    } else {
        print_password_strength(password, length, upper_case, lower_case, numeric, special);
    }

    return 0;
}