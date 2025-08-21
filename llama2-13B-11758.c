//LLAMA2-13B DATASET v1.0 Category: Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define MAX_GRATITUDE_MESSAGE_LENGTH 256

typedef struct {
    char message[MAX_GRATITUDE_MESSAGE_LENGTH];
    char name[MAX_STRING_LENGTH];
} gratitude_message_t;

void print_gratitude_message(gratitude_message_t message) {
    printf("--- Gratitude Message ---\n");
    printf("Name: %s\n", message.name);
    printf("Message: %s\n", message.message);
    printf("------------------------\n");
}

void generate_gratitude_message(gratitude_message_t *message) {
    char random_word[20];
    char *words[5];
    int i;

    // Generate a random word
    srand(time(NULL));
    for (i = 0; i < 5; i++) {
        random_word[i] = 'a' + (rand() % 26);
    }
    random_word[5] = '\0';

    // Append the random word to the message
    strncat(message->message, random_word, strlen(random_word));

    // Add the name to the message
    strncat(message->message, " from ", 1);
    strncat(message->message, message->name, strlen(message->name));
}

int main() {
    gratitude_message_t message;

    // Initialize the message structure
    message.name[0] = '\0';
    message.message[0] = '\0';

    // Generate a gratitude message
    generate_gratitude_message(&message);

    // Print the gratitude message
    print_gratitude_message(message);

    return 0;
}