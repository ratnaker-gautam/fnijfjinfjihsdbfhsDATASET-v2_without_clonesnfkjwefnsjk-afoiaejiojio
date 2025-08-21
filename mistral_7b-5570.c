//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_CHAR 100
#define MAX_WORD 20

void generate_random_char(char *str, int length) {
    int i;
    for (i = 0; i < length; i++) {
        str[i] = (rand() % 33 + 'A') & ~32; // generate random uppercase letter
    }
    str[length] = '\0';
}

int main() {
    srand(time(NULL));
    char message[MAX_WORD][MAX_CHAR];
    char word[MAX_CHAR];
    int i, j, length;

    printf("\033[2J"); // clear the console

    // generate random post-apocalyptic messages
    for (i = 0; i < 5; i++) {
        snprintf(message[i], sizeof(message[i]), "");

        strcpy(word, "In the ruins of a once great city, ");
        length = strlen(word);
        generate_random_char(message[i] + i, length);
        strcat(message[i], word);

        strcpy(word, "the survivors struggle to stay alive. ");
        length = strlen(word);
        generate_random_char(message[i] + strlen(message[i]), length);
        strcat(message[i], word);

        strcpy(word, "\n");
        length = strlen(word);
        generate_random_char(message[i] + strlen(message[i]), length);
        strcat(message[i], word);
    }

    // print random messages
    for (i = 0; i < 5; i++) {
        printf("%s", message[i]);
        sleep(2); // pause for 2 seconds to make it look cool
        system("clear"); // clear the console before printing the next message
    }

    return 0;
}