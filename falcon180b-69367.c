//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_COMMAND_ARGUMENTS 10

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int client_socket;
    struct sockaddr_in server_addr;
    char command[MAX_COMMAND_LENGTH];
    char argument[MAX_COMMAND_ARGUMENTS][MAX_COMMAND_LENGTH];
    int num_arguments;
    int i;

    // Connect to the server
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        fprintf(stderr, "Error: Failed to create socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error: Failed to connect to server\n");
        return 1;
    }

    // Send commands to the server
    while (fgets(command, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        num_arguments = 0;
        for (i = 0; i < MAX_COMMAND_ARGUMENTS; i++) {
            strcpy(argument[i], "");
        }
        char *token = strtok(command, " ");
        while (token!= NULL) {
            if (num_arguments >= MAX_COMMAND_ARGUMENTS) {
                break;
            }
            strcpy(argument[num_arguments], token);
            num_arguments++;
            token = strtok(NULL, " ");
        }

        // Send command to server
        send(client_socket, command, strlen(command), 0);
        for (i = 0; i < num_arguments; i++) {
            send(client_socket, argument[i], strlen(argument[i]), 0);
        }
    }

    // Receive responses from server
    char response[MAX_COMMAND_LENGTH];
    while (fgets(response, MAX_COMMAND_LENGTH, stdout)!= NULL) {
        printf("%s", response);
    }

    // Close the socket
    close(client_socket);
    return 0;
}