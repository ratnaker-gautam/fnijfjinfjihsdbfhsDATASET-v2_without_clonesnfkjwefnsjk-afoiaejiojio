//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    send(sock, "\r\n", 2, 0);
}

void read_response(int sock) {
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    struct sockaddr_in server_addr;
    int sock;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) error("ERROR opening socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("ERROR connecting to server");

    printf("Connected to %s\n", hostname);
    read_response(sock);

    char command[BUFFER_SIZE];
    
    // Authenticate the user
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sock, command);
    read_response(sock);

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sock, command);
    read_response(sock);

    // List messages
    send_command(sock, "LIST");
    read_response(sock);

    // Fetch a message (for example, message with id 1)
    send_command(sock, "RETR 1");
    read_response(sock);

    // Quit the session
    send_command(sock, "QUIT");
    read_response(sock);

    close(sock);
    return 0;
}