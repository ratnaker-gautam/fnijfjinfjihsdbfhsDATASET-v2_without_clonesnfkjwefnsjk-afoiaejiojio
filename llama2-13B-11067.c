//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 20
#define MAX_LOVE_MESSAGE_LENGTH 100

// Structure to store name and love message
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_LOVE_MESSAGE_LENGTH];
} love_message_t;

// Function to read love messages from file
love_message_t read_love_message(const char* filename) {
    // Open the file in read mode
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read the name and love message from the file
    char name[MAX_NAME_LENGTH];
    char message[MAX_LOVE_MESSAGE_LENGTH];
    fgets(name, MAX_NAME_LENGTH, file);
    fgets(message, MAX_LOVE_MESSAGE_LENGTH, file);

    // Close the file
    fclose(file);

    // Return the love message
    return (love_message_t) {
        .name = name,
        .message = message
    };
}

// Function to write love messages to file
void write_love_message(const char* filename, const love_message_t message) {
    // Open the file in write mode
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the name and love message to the file
    fprintf(file, "%s\n", message.name);
    fprintf(file, "%s\n", message.message);

    // Close the file
    fclose(file);
}

int main() {
    // Get the name of the file to read from
    char filename[100];
    printf("Enter the name of the file to read from: ");
    fgets(filename, 100, stdin);

    // Read the love message from the file
    love_message_t message = read_love_message(filename);

    // Print the name and love message
    printf("Name: %s\n", message.name);
    printf("Love message: %s\n", message.message);

    // Get the name of the file to write to
    char filename2[100];
    printf("Enter the name of the file to write to: ");
    fgets(filename2, 100, stdin);

    // Write the love message to the file
    write_love_message(filename2, message);

    return 0;
}