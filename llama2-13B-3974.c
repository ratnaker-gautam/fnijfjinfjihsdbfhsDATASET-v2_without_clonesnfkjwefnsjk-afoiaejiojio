//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

// Structure to store name and message
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} romantic_message_t;

// Function to read a romantic message from a file
romantic_message_t read_romantic_message(const char* filename) {
    // Open the file in read mode
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    // Read the name and message from the file
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    fgets(name, MAX_NAME_LENGTH, file);
    fgets(message, MAX_MESSAGE_LENGTH, file);

    // Close the file
    fclose(file);

    // Return the message
    return (romantic_message_t) { .name = name, .message = message };
}

// Function to write a romantic message to a file
void write_romantic_message(const char* filename, const romantic_message_t message) {
    // Open the file in write mode
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    // Write the name and message to the file
    fprintf(file, "%s\n%s", message.name, message.message);

    // Close the file
    fclose(file);
}

int main() {
    // Read a romantic message from a file
    romantic_message_t message = read_romantic_message("romantic_message.txt");

    // Print the name and message
    printf("Name: %s\nMessage: %s\n", message.name, message.message);

    // Write a new romantic message to a file
    write_romantic_message("new_romantic_message.txt", message);

    return 0;
}