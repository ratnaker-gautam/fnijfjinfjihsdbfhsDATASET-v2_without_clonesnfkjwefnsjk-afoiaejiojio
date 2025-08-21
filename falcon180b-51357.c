//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_RESPONSE_LENGTH 8192

typedef enum {
    STATE_COMMAND,
    STATE_RESPONSE,
} imap_state_t;

typedef struct {
    imap_state_t state;
    char command[MAX_COMMAND_LENGTH];
    char response[MAX_RESPONSE_LENGTH];
} imap_client_t;

void imap_client_init(imap_client_t* client) {
    client->state = STATE_COMMAND;
    client->command[0] = '\0';
    client->response[0] = '\0';
}

int imap_client_process_command(imap_client_t* client, const char* cmd) {
    strncpy(client->command, cmd, MAX_COMMAND_LENGTH - 1);
    client->command[MAX_COMMAND_LENGTH - 1] = '\0';

    printf("Sending command: %s\n", client->command);
    fflush(stdout);

    client->state = STATE_RESPONSE;
    return 0;
}

int imap_client_process_response(imap_client_t* client, const char* resp) {
    strncpy(client->response, resp, MAX_RESPONSE_LENGTH - 1);
    client->response[MAX_RESPONSE_LENGTH - 1] = '\0';

    printf("Received response: %s\n", client->response);
    fflush(stdout);

    client->state = STATE_COMMAND;
    return 0;
}

int main() {
    imap_client_t client;
    imap_client_init(&client);

    while (1) {
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "quit\n") == 0) {
            break;
        }

        imap_client_process_command(&client, input);
    }

    return 0;
}