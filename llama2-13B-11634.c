//LLAMA2-13B DATASET v1.0 Category: Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define GRATITUDE_WIDTH 80
#define GRATITUDE_HEIGHT 20

typedef struct {
    char name[GRATITUDE_WIDTH];
    char message[GRATITUDE_WIDTH];
} gratitude_message_t;

gratitude_message_t messages[GRATITUDE_HEIGHT];

void init_messages(void) {
    int i;
    for (i = 0; i < GRATITUDE_HEIGHT; i++) {
        messages[i].name[0] = '\0';
        messages[i].message[0] = '\0';
    }
}

void print_messages(void) {
    int i;
    for (i = 0; i < GRATITUDE_HEIGHT; i++) {
        printf("%s: %s\n", messages[i].name, messages[i].message);
    }
}

void add_message(const char *name, const char *message) {
    int i;
    for (i = 0; i < GRATITUDE_HEIGHT; i++) {
        if (strlen(messages[i].name) == 0) {
            strcpy(messages[i].name, name);
            strcpy(messages[i].message, message);
            break;
        }
    }
}

int main(void) {
    srand(time(NULL));

    init_messages();

    while (1) {
        int random_message_index = rand() % GRATITUDE_HEIGHT;
        char *random_name = messages[random_message_index].name;
        char *random_message = messages[random_message_index].message;

        printf("Gratitude message: %s - %s\n", random_name, random_message);

        add_message(random_name, random_message);

        sleep(rand() % 5 + 1);
    }

    return 0;
}