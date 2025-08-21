//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: dynamic
// Dynamic POP3 client example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define MAX_MSG_SIZE 1024

struct pop3_msg {
    char msg_id[256];
    char from[256];
    char subject[256];
    char date[256];
    char body[MAX_MSG_SIZE];
};

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        exit(1);
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error("socket() failed");
    }

    // Set up the server address
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0) {
        error("inet_pton() failed");
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("connect() failed");
    }

    // Read the welcome message from the server
    char buffer[MAX_MSG_SIZE];
    int n = read(sock, buffer, MAX_MSG_SIZE);
    if (n < 0) {
        error("read() failed");
    }
    buffer[n] = '\0';
    printf("%s\n", buffer);

    // Authenticate with the server
    char command[MAX_MSG_SIZE];
    snprintf(command, MAX_MSG_SIZE, "USER %s\r\n", argv[2]);
    if (write(sock, command, strlen(command)) < 0) {
        error("write() failed");
    }
    n = read(sock, buffer, MAX_MSG_SIZE);
    if (n < 0) {
        error("read() failed");
    }
    buffer[n] = '\0';
    printf("%s\n", buffer);

    // Get the message count
    snprintf(command, MAX_MSG_SIZE, "STAT\r\n");
    if (write(sock, command, strlen(command)) < 0) {
        error("write() failed");
    }
    n = read(sock, buffer, MAX_MSG_SIZE);
    if (n < 0) {
        error("read() failed");
    }
    buffer[n] = '\0';
    printf("%s\n", buffer);

    // Get the messages
    for (int i = 1; i <= atoi(buffer); i++) {
        snprintf(command, MAX_MSG_SIZE, "RETR %d\r\n", i);
        if (write(sock, command, strlen(command)) < 0) {
            error("write() failed");
        }
        n = read(sock, buffer, MAX_MSG_SIZE);
        if (n < 0) {
            error("read() failed");
        }
        buffer[n] = '\0';
        printf("%s\n", buffer);

        // Parse the message
        struct pop3_msg msg;
        char *ptr = strtok(buffer, " ");
        strcpy(msg.msg_id, ptr);
        ptr = strtok(NULL, " ");
        strcpy(msg.from, ptr);
        ptr = strtok(NULL, " ");
        strcpy(msg.subject, ptr);
        ptr = strtok(NULL, " ");
        strcpy(msg.date, ptr);
        ptr = strtok(NULL, "\r\n");
        strcpy(msg.body, ptr);

        // Print the message
        printf("Message %d:\n", i);
        printf("  From: %s\n", msg.from);
        printf("  Subject: %s\n", msg.subject);
        printf("  Date: %s\n", msg.date);
        printf("  Body: %s\n", msg.body);
    }

    // Close the socket
    close(sock);

    return 0;
}