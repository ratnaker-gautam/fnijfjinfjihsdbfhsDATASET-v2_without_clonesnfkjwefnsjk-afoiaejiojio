//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define MAXLINE 1024

void die(const char *message) {
    perror(message);
    exit(1);
}

void receive_email(int sock) {
    char buffer[MAXLINE];
    int n;

    // A simple command to list the emails on the server
    const char *cmd = "LIST\r\n";
    write(sock, cmd, strlen(cmd));

    // Read the server's response
    while ((n = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = 0; // null terminate the string
        printf("%s", buffer);
        // Break if the server responds with a termination line
        if (strstr(buffer, ".\r\n")) {
            break;
        }
    }
}

void retrieve_email(int sock, int email_number) {
    char command[MAXLINE];
    char buffer[MAXLINE];
    int n;

    // Create the RETR command to get the specific email
    snprintf(command, sizeof(command), "RETR %d\r\n", email_number);
    write(sock, command, strlen(command));

    // Read the email from the server
    while ((n = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = 0; // null terminate the string
        printf("%s", buffer);
        // Break if the server responds with a termination line
        if (strstr(buffer, ".\r\n")) {
            break;
        }
    }
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAXLINE];
    int n;

    // Server details
    const char *server_ip = "127.0.0.1"; // Replace with your POP3 server IP
    const char *username = "your_username"; // POP3 username
    const char *password = "your_password"; // POP3 password

    // Creating socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        die("Socket creation failed");
    }

    // Filling server information
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        die("Invalid address / Address not supported");
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Connection Failed");
    }

    // Read server greeting
    n = read(sock, buffer, sizeof(buffer) - 1);
    if (n > 0) {
        buffer[n] = 0; // null terminate the string
        printf("Server: %s", buffer);
    }

    // Authenticate user
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    write(sock, buffer, strlen(buffer));

    n = read(sock, buffer, sizeof(buffer) - 1);
    buffer[n] = 0;
    printf("Response: %s", buffer);

    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    write(sock, buffer, strlen(buffer));

    n = read(sock, buffer, sizeof(buffer) - 1);
    buffer[n] = 0;
    printf("Response: %s", buffer);

    // Now let's list the emails
    receive_email(sock);

    // Retrieve a specific email by number
    int email_number = 1; // You can change this based on your needs
    retrieve_email(sock, email_number);

    // Send quit command to the POP3 server
    write(sock, "QUIT\r\n", 7);
    n = read(sock, buffer, sizeof(buffer) - 1);
    buffer[n] = 0;
    printf("Response: %s", buffer);

    // Close the socket
    close(sock);
    return 0;
}