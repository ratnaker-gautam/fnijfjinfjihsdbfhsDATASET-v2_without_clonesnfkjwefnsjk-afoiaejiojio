//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_THREADS 10
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

void *check_password_strength(void *arg) {
    Password *password = (Password *) arg;
    int length = password->length;
    int upper_case = 0;
    int lower_case = 0;
    int digit = 0;
    int special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = password->password[i];
        if (isupper(c)) {
            upper_case = 1;
        } else if (islower(c)) {
            lower_case = 1;
        } else if (isdigit(c)) {
            digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '%' || c == '&' || c == '*' || c == '?' || c == '~') {
            special_char = 1;
        }
    }

    if (length >= 8 && upper_case && lower_case && digit && special_char) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;
    char input[MAX_PASSWORD_LENGTH];
    Password password;

    while (1) {
        printf("Enter a password to check its strength: ");
        fgets(input, MAX_PASSWORD_LENGTH, stdin);
        password.length = strlen(input);
        strcpy(password.password, input);

        if (thread_count >= MAX_THREADS) {
            printf("Maximum number of threads reached. Please wait for some threads to finish.\n");
        } else {
            pthread_create(&threads[thread_count], NULL, check_password_strength, &password);
            thread_count++;
        }
    }

    return 0;
}