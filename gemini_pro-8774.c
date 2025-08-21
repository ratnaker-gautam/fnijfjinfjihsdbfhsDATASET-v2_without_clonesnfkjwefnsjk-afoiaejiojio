//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(143);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the login command
    char *login_command = "LOGIN myusername mypassword\r\n";
    if (send(sock, login_command, strlen(login_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    char buffer[1024];
    int n = recv(sock, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Check the response
    if (strncmp(buffer, "+OK", 3) != 0) {
        printf("Login failed: %s\n", buffer);
        exit(EXIT_FAILURE);
    }

    // Send the list command
    char *list_command = "LIST \"\" *\r\n";
    if (send(sock, list_command, strlen(list_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    n = recv(sock, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Parse the response
    char *mailbox_list = strstr(buffer, "* LIST (");
    if (!mailbox_list) {
        printf("No mailboxes found\n");
        exit(EXIT_FAILURE);
    }

    // Print the mailbox list
    mailbox_list += 9;
    char *mailbox_end = strchr(mailbox_list, ')');
    if (!mailbox_end) {
        printf("Invalid mailbox list\n");
        exit(EXIT_FAILURE);
    }

    *mailbox_end = '\0';
    printf("Mailboxes:\n");
    char *mailbox = strtok(mailbox_list, " ");
    while (mailbox) {
        printf("  %s\n", mailbox);
        mailbox = strtok(NULL, " ");
    }

    // Send the logout command
    char *logout_command = "LOGOUT\r\n";
    if (send(sock, logout_command, strlen(logout_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sock);

    return 0;
}