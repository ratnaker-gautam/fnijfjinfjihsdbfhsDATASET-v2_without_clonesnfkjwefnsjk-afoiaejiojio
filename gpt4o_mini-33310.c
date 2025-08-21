//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define IMAP_PORT 993

// Function to connect to IMAP server
int connect_to_imap(const char *host) {
    struct sockaddr_in server;
    int sock;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(IMAP_PORT);
    
    if (inet_pton(AF_INET, host, &server.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(sock);
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection to IMAP server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to send and receive data
void send_receive(int sock, const char *command, char *response) {
    send(sock, command, strlen(command), 0);
    sleep(1); // Wait for server response
    recv(sock, response, BUFFER_SIZE, 0);
}

// Function to authenticate
void authenticate(int sock, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", username, password);
    send_receive(sock, command, response);
    printf("Login Response: %s\n", response);
}

// Function to list mailboxes
void list_mailboxes(int sock) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A002 LIST \"\" \"*\"\r\n");
    send_receive(sock, command, response);
    printf("Mailbox List Response: %s\n", response);
}

// Function to fetch a sample email's subject from the first mailbox
void fetch_sample_email_subject(int sock) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Select the first mailbox
    snprintf(command, sizeof(command), "A003 SELECT \"INBOX\"\r\n");
    send_receive(sock, command, response);
    printf("Select Mailbox Response: %s\n", response);

    // Fetch the first email
    snprintf(command, sizeof(command), "A004 FETCH 1 BODY[HEADER.FIELDS (SUBJECT)]\r\n");
    send_receive(sock, command, response);
    printf("Email Subject Response: %s\n", response);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <IMAP server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *imap_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sock = connect_to_imap(imap_server);

    authenticate(sock, username, password);
    list_mailboxes(sock);
    fetch_sample_email_subject(sock);

    close(sock);
    return EXIT_SUCCESS;
}