//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_LENGTH 32
#define MAX_PASS_LENGTH 64

int main(int argc, char *argv[]) {
    char passphrase[MAX_PASS_LENGTH + 1];
    char key[KEY_LENGTH + 1];
    int i, j;
    time_t seed;
    srand(time(&seed));

    printf("Enter a passphrase: ");
    if (fgets(passphrase, MAX_PASS_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }

    passphrase[strcspn(passphrase, "\n")] = '\0';

    for (i = 0; i < MAX_PASS_LENGTH; i++) {
        if (!isalnum(passphrase[i])) {
            fprintf(stderr, "Invalid passphrase\n");
            return 1;
        }
    }

    printf("Enter a key length (must be %d or greater): ", KEY_LENGTH);
    if (fgets(key, KEY_LENGTH + 1, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }

    key[strcspn(key, "\n")] = '\0';

    if (strlen(key) < KEY_LENGTH) {
        fprintf(stderr, "Key length must be %d or greater\n", KEY_LENGTH);
        return 1;
    }

    printf("Generating key...\n");

    for (i = 0; i < KEY_LENGTH; i++) {
        j = rand() % 26 + 'a';
        if (isupper(j)) {
            j += 'A' - 'a';
        }
        key[i] = j;
    }

    printf("Key: %s\n", key);

    return 0;
}