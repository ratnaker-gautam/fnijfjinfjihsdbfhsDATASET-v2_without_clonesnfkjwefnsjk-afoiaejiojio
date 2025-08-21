//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
// POP3 Client Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        return 1;
    }

    // Get command line arguments
    char *hostname = argv[1];
    char *username = argv[2];

    // Create a socket for the POP3 connection
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up the server address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the POP3 server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the USER command to the server
    char buf[BUFSIZE];
    snprintf(buf, BUFSIZE, "USER %s\r\n", username);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the server
    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Check if the response is positive
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Invalid response from server: %s\n", buf);
        return 1;
    }

    // Send the PASS command to the server
    snprintf(buf, BUFSIZE, "PASS %s\r\n", getpass("Password: "));
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the server
    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Check if the response is positive
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Invalid response from server: %s\n", buf);
        return 1;
    }

    // Send the STAT command to the server
    snprintf(buf, BUFSIZE, "STAT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the server
    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Check if the response is positive
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Invalid response from server: %s\n", buf);
        return 1;
    }

    // Parse the response to get the number of messages
    int num_messages = atoi(buf + 4);

    // Loop through each message
    for (int i = 1; i <= num_messages; i++) {
        // Send the RETR command to the server
        snprintf(buf, BUFSIZE, "RETR %d\r\n", i);
        if (send(sock, buf, strlen(buf), 0) < 0) {
            perror("send");
            return 1;
        }

        // Read the response from the server
        if (recv(sock, buf, BUFSIZE, 0) < 0) {
            perror("recv");
            return 1;
        }

        // Check if the response is positive
        if (strncmp(buf, "+OK", 3) != 0) {
            fprintf(stderr, "Invalid response from server: %s\n", buf);
            return 1;
        }

        // Read the message from the server
        if (recv(sock, buf, BUFSIZE, 0) < 0) {
            perror("recv");
            return 1;
        }

        // Print the message
        printf("Message %d:\n%s\n", i, buf);
    }

    // Send the QUIT command to the server
    snprintf(buf, BUFSIZE, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}