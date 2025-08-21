//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(143); // IMAP port
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a login command
    char *login_cmd = "LOGIN username password\r\n";
    if (send(sockfd, login_cmd, strlen(login_cmd), 0) < 0) {
        perror("Error sending login command");
        exit(1);
    }

    // Receive the server's response
    char response[1024];
    if (recv(sockfd, response, sizeof(response), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Check if the login was successful
    if (strncmp(response, "+OK", 3) != 0) {
        printf("Login failed: %s", response);
        exit(1);
    }

    // Send a list command
    char *list_cmd = "LIST \"\"\r\n";
    if (send(sockfd, list_cmd, strlen(list_cmd), 0) < 0) {
        perror("Error sending list command");
        exit(1);
    }

    // Receive the server's response
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Parse the response
    char *line = strtok(response, "\r\n");
    while (line != NULL) {
        // Check if the line is a folder listing
        if (strncmp(line, "* LIST (", 8) == 0) {
            // Extract the folder name
            char *folder_name = strchr(line, '"') + 1;
            *strchr(folder_name, '"') = '\0';

            // Print the folder name
            printf("%s\n", folder_name);
        }

        // Get the next line
        line = strtok(NULL, "\r\n");
    }

    // Close the socket
    close(sockfd);

    return 0;
}