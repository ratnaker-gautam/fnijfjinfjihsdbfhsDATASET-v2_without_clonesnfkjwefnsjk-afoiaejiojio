//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_RESPONSE_LENGTH 1000
#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASSWORD "password"

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_RESPONSE_LENGTH];
    char command[MAX_COMMAND_LENGTH];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Connected to POP3 server.\n");

    while (true) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        int len = strlen(command);
        if (len > 0 && command[len-1] == '\n') {
            command[--len] = '\0';
        }

        send(sock, command, strlen(command), 0);

        memset(buffer, 0, MAX_RESPONSE_LENGTH);
        int bytes_received = recv(sock, buffer, MAX_RESPONSE_LENGTH, 0);

        if (bytes_received <= 0) {
            printf("Disconnected from POP3 server.\n");
            break;
        }

        printf("Received response: %s", buffer);
    }

    close(sock);

    return 0;
}