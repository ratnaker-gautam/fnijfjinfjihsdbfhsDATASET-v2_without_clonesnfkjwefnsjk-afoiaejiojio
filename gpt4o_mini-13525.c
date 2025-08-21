//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *message;
} LoveLetter;

LoveLetter* createLoveLetter(const char *name, const char *message) {
    LoveLetter *letter = (LoveLetter *)malloc(sizeof(LoveLetter));
    if (letter == NULL) {
        printf("The heart aches — unable to allocate memory for your love letter.\n");
        return NULL;
    }

    letter->name = (char *)malloc(strlen(name) + 1);
    if (letter->name == NULL) {
        printf("Oh! The memory fails me, I cannot write your name.\n");
        free(letter);
        return NULL;
    }
    strcpy(letter->name, name);

    letter->message = (char *)malloc(strlen(message) + 1);
    if (letter->message == NULL) {
        printf("Alas! My words are lost as I cannot allocate memory for your message.\n");
        free(letter->name);
        free(letter);
        return NULL;
    }
    strcpy(letter->message, message);

    return letter;
}

void sendLoveLetter(const LoveLetter *letter) {
    if (letter == NULL) {
        printf("Without a letter, my heart is empty.\n");
        return;
    }
    printf("Dear %s,\n\n", letter->name);
    printf("%s\n\nYours forever,\nYour Secret Admirer\n", letter->message);
}

void freeLoveLetter(LoveLetter *letter) {
    if (letter) {
        free(letter->name);
        free(letter->message);
        free(letter);
    }
}

int main() {
    printf("In the garden of affection, we pen our love...\n");

    char *loverName = (char *)malloc(30 * sizeof(char));
    char *loveMessage = (char *)malloc(256 * sizeof(char));

    if (loverName == NULL || loveMessage == NULL) {
        printf("Oh, how cruel this world can be! Failed to allocate names or messages...\n");
        free(loverName);
        free(loveMessage);
        return 1;
    }

    printf("Enter the name of your beloved: ");
    fgets(loverName, 30, stdin);
    loverName[strcspn(loverName, "\n")] = '\0'; // Remove trailing newline

    printf("Write your romantic message: ");
    fgets(loveMessage, 256, stdin);
    loveMessage[strcspn(loveMessage, "\n")] = '\0'; // Remove trailing newline

    printf("\nThe moment has arrived to send your love:\n");
    
    LoveLetter *letter = createLoveLetter(loverName, loveMessage);
    sendLoveLetter(letter);
    
    freeLoveLetter(letter);

    free(loverName);
    free(loveMessage);

    printf("Your love transcends, and now drifts into the hearts of angels.\n");
    return 0;
}