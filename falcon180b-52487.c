//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECKSUM_LENGTH 8 // Length of the checksum in bytes

// Function to calculate the checksum of a message
void calc_checksum(char* message, char* checksum) {
    int sum = 0;
    for (int i = 0; i < strlen(message); i++) {
        sum += message[i];
    }
    sprintf(checksum, "%02X", sum % 256);
}

// Function to verify the checksum of a message
int verify_checksum(char* message, char* checksum) {
    char expected_checksum[CHECKSUM_LENGTH + 1] = {0};
    calc_checksum(message, expected_checksum);
    if (strcmp(checksum, expected_checksum) == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to read a message from the user
void read_message(char* message) {
    printf("Enter message: ");
    fgets(message, 1024, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character
}

// Function to display the checksum of a message
void display_checksum(char* message, char* checksum) {
    printf("Checksum: %s\n", checksum);
}

int main() {
    char message[1024] = {0};
    char checksum[CHECKSUM_LENGTH + 1] = {0};

    read_message(message);
    calc_checksum(message, checksum);
    display_checksum(message, checksum);

    if (verify_checksum(message, checksum)) {
        printf("Message is valid.\n");
    } else {
        printf("Message is corrupted.\n");
    }

    return 0;
}