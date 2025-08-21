//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_COMMAND_LENGTH 100

// Struct to hold command and response
typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char response[MAX_COMMAND_LENGTH];
} command_response_t;

// Function prototypes
void process_command(char* command, command_response_t* response);
int is_valid_command(char* command);

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    command_response_t response;

    printf("Smart Home Light Control\n");
    printf("Enter commands followed by ENTER:\n");

    while (TRUE) {
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0'; // Remove newline character

        if (strcmp(input_buffer, "quit") == 0) {
            break;
        }

        process_command(input_buffer, &response);
        printf("%s\n", response.response);
    }

    return 0;
}

void process_command(char* command, command_response_t* response) {
    strcpy(response->command, command);

    if (is_valid_command(command)) {
        if (strcmp(command, "on") == 0) {
            strcpy(response->response, "Lights turned on.");
        } else if (strcmp(command, "off") == 0) {
            strcpy(response->response, "Lights turned off.");
        } else if (strcmp(command, "dim") == 0) {
            strcpy(response->response, "Lights dimmed.");
        } else {
            strcpy(response->response, "Invalid command.");
        }
    } else {
        strcpy(response->response, "Invalid command.");
    }
}

int is_valid_command(char* command) {
    if (strcmp(command, "on") == 0 ||
        strcmp(command, "off") == 0 ||
        strcmp(command, "dim") == 0) {
        return TRUE;
    }

    return FALSE;
}