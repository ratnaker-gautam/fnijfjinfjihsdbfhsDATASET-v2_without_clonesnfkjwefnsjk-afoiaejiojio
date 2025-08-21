//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: funny
/*
 * Time Travel Simulator
 * A funny example program
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NAME 32
#define MAX_MESSAGE 128

typedef struct {
    char name[MAX_NAME];
    char message[MAX_MESSAGE];
} message_t;

void print_message(message_t* msg) {
    printf("[%s]: %s\n", msg->name, msg->message);
}

int main() {
    srand(time(NULL));

    message_t messages[10];
    for (int i = 0; i < 10; i++) {
        strcpy(messages[i].name, "");
        strcpy(messages[i].message, "");
    }

    int i = 0;
    while (1) {
        char name[MAX_NAME];
        char message[MAX_MESSAGE];

        printf("Enter a name: ");
        fgets(name, MAX_NAME, stdin);
        printf("Enter a message: ");
        fgets(message, MAX_MESSAGE, stdin);

        strcpy(messages[i].name, name);
        strcpy(messages[i].message, message);

        i++;

        if (i >= 10) {
            break;
        }
    }

    printf("Here are your messages:\n");
    for (int i = 0; i < 10; i++) {
        print_message(&messages[i]);
    }

    return 0;
}