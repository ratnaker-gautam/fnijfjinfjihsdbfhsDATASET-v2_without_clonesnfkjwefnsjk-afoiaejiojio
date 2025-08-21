//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define MAX_SIZE 1024

void handle_response(int sock) {
    char buffer[MAX_SIZE];
    while (1) {
        memset(buffer, 0, MAX_SIZE);
        int bytes_received = recv(sock, buffer, MAX_SIZE - 1, 0);
        if (bytes_received <= 0) {
            break; // Connection closed or error
        }
        printf("%s", buffer);
    }
}

void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <pop3_server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *pop3_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(POP3_PORT);
    
    if (inet_pton(AF_INET, pop3_server, &server_address.sin_addr) <= 0) {
        perror("Invalid address");
        close(sock);
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    handle_response(sock);
    
    // Send USER command
    char command[MAX_SIZE];
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sock, command);
    handle_response(sock);
    
    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sock, command);
    handle_response(sock);
    
    // Send LIST command
    send_command(sock, "LIST\r\n");
    handle_response(sock);
    
    // Send RETR command for first message
    snprintf(command, sizeof(command), "RETR 1\r\n");
    send_command(sock, command);
    handle_response(sock);

    // Send QUIT command to exit
    send_command(sock, "QUIT\r\n");
    handle_response(sock);

    close(sock);
    return 0;
}