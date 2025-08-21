//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_TRIES 3

// Function to calculate the entropy of a given string
double entropy(char *str, int length) {
    int counts[256] = {0};
    double sum = 0;
    int i;

    // Count the occurrences of each character
    for (i = 0; i < length; i++)
        counts[(int)str[i]]++;

    // Calculate the entropy
    for (i = 0; i < 256; i++) {
        double prob = (double)counts[i] / length;
        sum += prob * log2(prob);
    }

    return sum * log2(256.0);
}

// Function to check the strength of a given password
int check_password_strength(char *password) {
    int length = strlen(password);
    int tries = 0;

    if (length < MIN_LENGTH) {
        printf("Password is too short.\n");
        return 0;
    }

    srand(time(NULL));
    for (int i = 0; i < MAX_TRIES; i++) {
        char random_string[length];
        for (int j = 0; j < length; j++)
            random_string[j] = rand() % 26 + 'a';

        double random_entropy = entropy(random_string, length);

        double password_entropy = entropy(password, length);

        if (password_entropy > random_entropy) {
            printf("Password is strong.\n");
            return 1;
        }

        tries++;
        if (tries == MAX_TRIES) {
            printf("Password is weak. Please try again.\n");
            return 0;
        }
    }

    return 0;
}

int main() {
    char password[MIN_LENGTH + 1];

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    password[strcspn(password, "\n")] = '\0';

    int strength = check_password_strength(password);

    if (strength)
        printf("Password is very strong.\n");
    else
        printf("Password is weak. Please try again.\n");

    return 0;
}