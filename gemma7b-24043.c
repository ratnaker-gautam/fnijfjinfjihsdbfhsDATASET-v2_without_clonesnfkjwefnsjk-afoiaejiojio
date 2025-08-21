//Gemma-7B DATASET v1.0 Category: System administration ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 256

typedef struct {
    char name[256];
    char type[256];
    int port;
    char status[256];
} Server;

Server servers[100];

void update_server_status(char *status) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(servers[i].name, status) == 0) {
            strcpy(servers[i].status, status);
        }
    }
}

int main() {
    int i;
    char cmd[MAX_CMD_LEN];

    // Initialize servers
    for (i = 0; i < 100; i++) {
        strcpy(servers[i].name, "");
        strcpy(servers[i].type, "");
        servers[i].port = 0;
        strcpy(servers[i].status, "");
    }

    // Loop until user enters quit command
    while (1) {
        printf("Enter command: ");
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Parse command
        char *command = strtok(cmd, " ");
        char *param = strtok(NULL, " ");

        // Check if command is valid
        if (strcmp(command, "add") == 0) {
            // Add new server
            add_server(param);
        } else if (strcmp(command, "status") == 0) {
            // Get server status
            get_server_status(param);
        } else if (strcmp(command, "quit") == 0) {
            // Quit
            exit(0);
        } else {
            // Invalid command
            printf("Invalid command.\n");
        }
    }

    return 0;
}

void add_server(char *param) {
    int i;
    for (i = 0; i < 100; i++) {
        if (servers[i].name[0] == '\0') {
            strcpy(servers[i].name, param);
            servers[i].port = 8080 + i;
            strcpy(servers[i].status, "Online");
            break;
        }
    }

    if (i == 100) {
        printf("Error: No more servers can be added.\n");
    }
}

void get_server_status(char *param) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(servers[i].name, param) == 0) {
            printf("Status: %s\n", servers[i].status);
            break;
        }
    }

    if (i == 100) {
        printf("Error: Server not found.\n");
    }
}