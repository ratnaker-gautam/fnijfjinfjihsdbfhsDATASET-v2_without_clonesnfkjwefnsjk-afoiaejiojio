//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define FTP_PORT 21
#define MAX_BUF_SIZE 1024

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Initialize the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the welcome message from the server
    char buf[MAX_BUF_SIZE];
    if (recv(sock, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Welcome message: %s\n", buf);

    // Send the username to the server
    char username[] = "user";
    if (send(sock, username, strlen(username) + 1, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the password prompt from the server
    if (recv(sock, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Password prompt: %s\n", buf);

    // Send the password to the server
    char password[] = "password";
    if (send(sock, password, strlen(password) + 1, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the login response from the server
    if (recv(sock, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Login response: %s\n", buf);

    // Send the CWD command to the server to change the directory
    char cwd_command[] = "CWD /home/user";
    if (send(sock, cwd_command, strlen(cwd_command) + 1, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response to the CWD command from the server
    if (recv(sock, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Response to CWD command: %s\n", buf);

    // Send the LIST command to the server to list the files in the current directory
    char list_command[] = "LIST";
    if (send(sock, list_command, strlen(list_command) + 1, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response to the LIST command from the server
    while (1) {
        if (recv(sock, buf, MAX_BUF_SIZE, 0) == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }
        if (strcmp(buf, ".\r\n") == 0) {
            break;
        }
        printf("%s", buf);
    }

    // Send the QUIT command to the server to close the connection
    char quit_command[] = "QUIT";
    if (send(sock, quit_command, strlen(quit_command) + 1, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}