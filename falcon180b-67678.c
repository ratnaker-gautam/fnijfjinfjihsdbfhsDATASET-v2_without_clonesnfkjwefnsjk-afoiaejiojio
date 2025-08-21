//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 512
#define MAX_RESPONSE_LENGTH 1024

enum {
    STATE_COMMAND,
    STATE_RESPONSE
} state;

char command_buffer[MAX_COMMAND_LENGTH];
int command_length;

char response_buffer[MAX_RESPONSE_LENGTH];
int response_length;

void process_command(char *command) {
    if (strcmp(command, "LOGIN") == 0) {
        printf("LOGIN command received.\n");
    } else if (strcmp(command, "LOGOUT") == 0) {
        printf("LOGOUT command received.\n");
    } else if (strcmp(command, "SELECT") == 0) {
        printf("SELECT command received.\n");
    } else if (strcmp(command, "FETCH") == 0) {
        printf("FETCH command received.\n");
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void process_response(char *response) {
    if (response[0] == '*') {
        printf("Response: %s\n", &response[1]);
    } else {
        printf("Error: %s\n", response);
    }
}

int main() {
    state = STATE_COMMAND;

    while (1) {
        char c;
        while ((c = getchar())!= '\n' && c!= EOF) {
            if (command_length >= MAX_COMMAND_LENGTH) {
                printf("Command too long.\n");
                state = STATE_COMMAND;
                command_length = 0;
                break;
            }
            command_buffer[command_length++] = tolower(c);
        }
        command_buffer[command_length] = '\0';

        if (c == EOF) {
            break;
        }

        if (state == STATE_COMMAND) {
            process_command(command_buffer);
        } else if (state == STATE_RESPONSE) {
            strcat(response_buffer, "\r\n");
            strcat(response_buffer, command_buffer);
            process_response(response_buffer);
            memset(response_buffer, 0, MAX_RESPONSE_LENGTH);
            state = STATE_COMMAND;
        }
    }

    return 0;
}