//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_RESPONSE_LENGTH 10240

enum {
    IMAP_STATE_COMMAND,
    IMAP_STATE_RESPONSE,
};

struct imap_client {
    int state;
    char input_buffer[MAX_COMMAND_LENGTH];
    int input_pos;
    char output_buffer[MAX_RESPONSE_LENGTH];
    int output_pos;
};

static void imap_client_reset(struct imap_client *client)
{
    client->state = IMAP_STATE_COMMAND;
    client->input_pos = 0;
    client->output_pos = 0;
    memset(client->input_buffer, 0, sizeof(client->input_buffer));
    memset(client->output_buffer, 0, sizeof(client->output_buffer));
}

static int imap_client_process_command(struct imap_client *client)
{
    char *command = client->input_buffer;
    char *response = "OK";

    if (strcmp(command, "LOGIN") == 0) {
        response = "OK LOGIN completed";
    } else if (strcmp(command, "LOGOUT") == 0) {
        response = "OK LOGOUT completed";
    } else if (strcmp(command, "SELECT") == 0) {
        response = "OK SELECT completed";
    } else if (strcmp(command, "FETCH") == 0) {
        response = "OK FETCH completed";
    } else {
        response = "NO Invalid command";
    }

    imap_client_reset(client);

    return strlen(response);
}

int main()
{
    struct imap_client client;
    imap_client_reset(&client);

    while (1) {
        printf("> ");
        fgets(client.input_buffer, sizeof(client.input_buffer), stdin);

        int response_length = imap_client_process_command(&client);
        printf("%s\n", client.output_buffer);
    }

    return 0;
}