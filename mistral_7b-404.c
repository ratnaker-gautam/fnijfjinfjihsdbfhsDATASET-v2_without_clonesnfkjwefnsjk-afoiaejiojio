//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 16
#define CHAR_COUNT 42
#define RANDOM(x) (rand() % x)

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void shuffle_array(char *arr, int len) {
    for (int i = len - 1; i > 0; --i) {
        int r = RANDOM(i + 1);
        char temp = arr[i];
        arr[i] = arr[r];
        arr[r] = temp;
    }
}

char *generate_password(int length) {
    char *password = calloc(length + 1, sizeof(char));
    if (!password) die("Memory allocation failed.");

    const char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+{}<>:?><=~`|";
    int chars_len = strlen(chars);

    for (int i = 0; i < length; ++i) {
        password[i] = chars[RANDOM(chars_len)];
    }

    shuffle_array(password, length);
    password[length] = '\0';

    return password;
}

int main(void) {
    srand(time(NULL));

    int length = RANDOM(MAX_LENGTH - MIN_LENGTH + MIN_LENGTH);
    char *password = generate_password(length);

    printf("Generated Password: %s\n", password);
    free(password);

    return EXIT_SUCCESS;
}