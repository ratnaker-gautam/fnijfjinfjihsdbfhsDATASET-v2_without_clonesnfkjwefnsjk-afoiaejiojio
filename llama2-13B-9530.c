//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

struct knight {
    char name[MAX_NAME_LEN];
    int age;
};

void joust_error(const char *msg) {
    printf("O woe is me! %s\n", msg);
}

int main() {
    struct knight knight;

    // armor up
    knight.name[0] = 'S';
    knight.name[1] = 'i';
    knight.name[2] = 'r';
    knight.name[3] = 'r';
    knight.name[4] = 'a';
    knight.name[5] = 'm';
    knight.name[6] = 'u';
    knight.name[7] = 's';
    knight.name[8] = 'e';
    knight.name[9] = '\0';
    knight.age = 25;

    // charge into battle
    if (strlen(knight.name) > MAX_NAME_LEN) {
        joust_error("Thy name is too long, good sir!");
    }

    if (knight.age < 0 || knight.age > MAX_AGE) {
        joust_error("Thy age doth not compute, knave!");
    }

    // do battle
    if (knight.name[0] != 'S') {
        joust_error("Thou art not a true knight, sir!");
    }

    // victory!
    printf("Huzzah! Thou hast proven thyself a true knight of C!\n");

    return 0;
}