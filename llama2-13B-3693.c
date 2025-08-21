//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

// Structure to store name and message
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} romantic_message_t;

// Function to read a romantic message from a file
romantic_message_t read_romantic_message(const char *file_name) {
    // Open the file in read mode
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_name);
        return;
    }

    // Read the name and message from the file
    char line[1024];
    gets(line, sizeof(line), file);
    char *name_ptr = strtok(line, " ");
    char *message_ptr = strtok(NULL, "\n");

    // Create a struct to store the name and message
    romantic_message_t message;
    strcpy(message.name, name_ptr);
    strcpy(message.message, message_ptr);

    // Close the file
    fclose(file);

    return message;
}

// Function to write a romantic message to a file
void write_romantic_message(const char *file_name, const romantic_message_t *message) {
    // Open the file in write mode
    FILE *file = fopen(file_name, "w");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_name);
        return;
    }

    // Write the name and message to the file
    fprintf(file, "%s ", message->name);
    fprintf(file, "%s\n", message->message);

    // Close the file
    fclose(file);
}

int main() {
    // Read a romantic message from a file
    romantic_message_t message = read_romantic_message("romantic_message.txt");

    // Print the name and message
    printf("Name: %s\nMessage: %s\n", message.name, message.message);

    // Write a new romantic message to a file
    write_romantic_message("new_romantic_message.txt", &message);

    return 0;
}