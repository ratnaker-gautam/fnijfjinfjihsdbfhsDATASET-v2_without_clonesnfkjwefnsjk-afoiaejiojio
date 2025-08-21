//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define SERVER_PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char hostname[32];
    char command[MAX_LINE];
    char response[MAX_LINE];
    int command_len;
    int response_len;
    int bytes_received;
    char *line;

    // Connect to POP3 server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    strcpy(hostname, "pop.gmail.com");
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Authenticate with server
    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_LINE, stdin);
        command_len = strlen(command);

        // Remove newline character
        command[command_len - 1] = '\0';

        // Send command to server
        if (send(sock, command, command_len, 0) == -1) {
            printf("Error sending command\n");
            exit(1);
        }

        // Receive response from server
        bytes_received = 0;
        response[0] = '\0';
        while (bytes_received < MAX_LINE - 1) {
            bytes_received += recv(sock, response + bytes_received, MAX_LINE - bytes_received, 0);
        }
        response[bytes_received] = '\0';

        // Print response
        printf("Server response:\n%s", response);

        // Check for end of session
        line = strstr(response, ".");
        if (line!= NULL) {
            printf("Session ended\n");
            break;
        }
    }

    // Close connection
    close(sock);

    return 0;
}