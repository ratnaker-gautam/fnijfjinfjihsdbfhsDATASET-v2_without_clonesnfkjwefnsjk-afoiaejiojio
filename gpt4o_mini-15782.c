//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOVE_LETTERS 5
#define LETTER_LENGTH 128

typedef struct {
    char sender[50];
    char recipient[50];
    char message[LETTER_LENGTH];
    time_t timestamp;
} LoveLetter;

void createLoveLetter(LoveLetter *letter, const char *sender, const char *recipient, const char *message) {
    strncpy(letter->sender, sender, sizeof(letter->sender) - 1);
    strncpy(letter->recipient, recipient, sizeof(letter->recipient) - 1);
    strncpy(letter->message, message, sizeof(letter->message) - 1);
    letter->timestamp = time(NULL);
}

void displayLoveLetter(const LoveLetter *letter) {
    char time_buffer[30];
    struct tm *tm_info;

    tm_info = localtime(&letter->timestamp);
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    
    printf("From: %s\nTo: %s\nAt: %s\nContent:\n%s\n\n", 
           letter->sender, letter->recipient, time_buffer, letter->message);
}

void serenadeYourLove(LoveLetter *letters, int *count) {
    const char *cupid = "Cupid";
    const char *beloved = "Beloved";

    printf("Write your love letter...\n");
    for (int i = 0; i < MAX_LOVE_LETTERS; i++) {
        char message[LETTER_LENGTH];
        printf("Enter your romantic message (Letter %d of %d): ", i + 1, MAX_LOVE_LETTERS);
        fgets(message, LETTER_LENGTH, stdin);
        message[strcspn(message, "\n")] = 0; // Remove the newline character

        createLoveLetter(&letters[i], cupid, beloved, message);
        (*count)++;
    }
}

void expressAffection(int count, LoveLetter *letters) {
    for (int i = 0; i < count; i++) {
        displayLoveLetter(&letters[i]);
        printf("Sending love... Please wait...\n");
        sleep(1); // Simulating time taken to send each letter
    }
    printf("All love letters sent, filled with passion and devotion!\n");
}

int main() {
    LoveLetter loveLetters[MAX_LOVE_LETTERS];
    int letterCount = 0;

    serenadeYourLove(loveLetters, &letterCount);
    expressAffection(letterCount, loveLetters);
    
    printf("In the realm of love, our letters will echo through time.\n");

    return 0;
}