//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 12
#define CHAR_COUNT 4
#define LOWER 97
#define UPPER 91
#define DIGITS 48
#define SPECIAL 33

int main() {
    char password[LENGTH + 1];
    int i, j, count[CHAR_COUNT];

    srand(time(NULL));

    for (i = 0; i < CHAR_COUNT; i++) {
        count[i] = 0;
    }

    for (i = 0; i < LENGTH; i++) {
        int type = rand() % CHAR_COUNT;
        int char_num;

        switch (type) {
            case 0:
                char_num = rand() % 26 + LOWER;
                if (!count[0] || (i > 0 && password[i - 1] != char_num && password[i - 1] != char_num + 32)) {
                    password[i] = (char)char_num;
                    count[type]++;
                } else {
                    i--;
                }
                break;
            case 1:
                char_num = rand() % 10 + DIGITS;
                if (!count[1] || (i > 0 && password[i - 1] != char_num)) {
                    password[i] = (char)char_num;
                    count[type]++;
                } else {
                    i--;
                }
                break;
            case 2:
                char_num = rand() % 32 + SPECIAL;
                if (!count[2] || (i > 0 && password[i - 1] != char_num && password[i - 1] != char_num + 32)) {
                    password[i] = (char)char_num;
                    count[type]++;
                } else {
                    i--;
                }
                break;
        }
    }

    password[LENGTH] = '\0';
    printf("Generated Password: %s\n", password);

    return 0;
}