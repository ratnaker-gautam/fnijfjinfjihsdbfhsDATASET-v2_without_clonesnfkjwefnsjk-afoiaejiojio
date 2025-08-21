//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 16
#define CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-={}[]|\\:;\"<>,.?/~`"

int main() {
    char password[LENGTH + 1];
    int i, j, randomIndex1, randomIndex2;

    srand(time(NULL));

    printf("Fate hath decreed our secret love shall not be hidden,\n");
    printf("Thus, let us generate a password to keep it strong and sound.\n");

    for (i = 0; i < LENGTH; i++) {
        password[i] = CHARS[rand() % (sizeof(CHARS) - 1)];
    }

    password[LENGTH] = '\0';

    printf("But soft, what light through yonder window breaks?\n");
    printf("Why, 'tis the eye of Secure Password Generator!\n");
    printf("Behold the password that Romeo and Juliet shall share:\n");

    for (i = 0; i < LENGTH; i++) {
        printf("%c", password[i]);
    }

    printf("Now hide this password, lest the world should find it out,\n");
    printf("For love that is not secret, like the night itself, is not secure.\n");

    for (i = 0; i < LENGTH; i++) {
        randomIndex1 = rand() % LENGTH;
        randomIndex2 = rand() % LENGTH;

        if (i != randomIndex1 && i != randomIndex2) {
            j = password[i];
            password[i] = password[randomIndex1];
            password[randomIndex1] = j;
        }
    }

    printf("But lo, a shuffling in the night!\n");
    printf("Fear not, dear Juliet, for our password is safe and sound,\n");
    printf("Though the stars may tremble and the heavens shift,\n");
    printf("Our secret love, and our secure password, remain.\n");

    return 0;
}