//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a letter
typedef struct Letter {
    char sender[50];
    char receiver[50];
    char subject[100];
    char body[500];
} Letter;

// Function to create a new letter
Letter create_letter(const char *sender, const char *receiver, const char *subject, const char *body) {
    Letter new_letter;
    strncpy(new_letter.sender, sender, sizeof(new_letter.sender));
    strncpy(new_letter.receiver, receiver, sizeof(new_letter.receiver));
    strncpy(new_letter.subject, subject, sizeof(new_letter.subject));
    strncpy(new_letter.body, body, sizeof(new_letter.body));
    return new_letter;
}

// Function to display a letter
void display_letter(const Letter *letter) {
    printf("From: %s\n", letter->sender);
    printf("To: %s\n", letter->receiver);
    printf("Subject: %s\n\n", letter->subject);
    printf("%s\n", letter->body);
}

// Function to send a letter
void send_letter(const Letter *letter) {
    printf("Sending herald with the following message:\n");
    display_letter(letter);
    printf("\nThe herald has been dispatched to %s.\n", letter->receiver);
}

// Function to check for new letters (just a simulation)
void check_new_letters(const char *recipient) {
    printf("Checking for new letters for %s...\n", recipient);
    // For simplicity, we will simulate that we always find one new letter
    printf("A new letter has arrived!\n");
}

// Function to read a letter (in this medieval style, it would be from a scroll)
void read_scroll() {
    // Simulation of reading a scroll
    printf("You unroll the scroll to reveal the contents...\n\n");
}

// The main function, where our medieval email client begins
int main() {
    char sender[] = "Sir Lancelot";
    char receiver[] = "Lady Guinevere";
    char subject[] = "An Invitation to the Grand Feast";
    char body[] = "Dear Lady, I humbly invite you to the grand feast at Camelot.\nYour gracious presence would honor us...\nWith kind regards,\nSir Lancelot";

    // Create a new letter
    Letter letter = create_letter(sender, receiver, subject, body);

    // Send the letter
    send_letter(&letter);

    // Check for new letters
    check_new_letters(receiver);

    // Simulate reading the new scroll (letter)
    read_scroll();
    display_letter(&letter);

    // End the medieval email client
    printf("\nThe day is done. Your letters have been sent and stored in the castle archives.\n");

    return 0;
}