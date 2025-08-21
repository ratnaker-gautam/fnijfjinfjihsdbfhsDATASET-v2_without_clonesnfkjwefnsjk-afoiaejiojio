//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define POP3_PORT 110

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char hostname[256];
    char username[256];
    char password[256];
    char command[MAX_LINE];
    char response[MAX_LINE];
    int ret;
    int i;

    // Prompt user for hostname, username, and password
    printf("Enter hostname: ");
    fgets(hostname, sizeof(hostname), stdin);
    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    // Connect to server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, hostname, &server.sin_addr) < 0) {
        printf("Error converting hostname to IP address\n");
        exit(1);
    }

    ret = connect(sock, (struct sockaddr *)&server, sizeof(server));
    if (ret < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send USER command
    sprintf(command, "USER %s\r\n", username);
    ret = send(sock, command, strlen(command), 0);
    if (ret < 0) {
        printf("Error sending USER command\n");
        exit(1);
    }

    // Send PASS command
    sprintf(command, "PASS %s\r\n", password);
    ret = send(sock, command, strlen(command), 0);
    if (ret < 0) {
        printf("Error sending PASS command\n");
        exit(1);
    }

    // Send STAT command
    sprintf(command, "STAT\r\n");
    ret = send(sock, command, strlen(command), 0);
    if (ret < 0) {
        printf("Error sending STAT command\n");
        exit(1);
    }

    // Receive response
    ret = recv(sock, response, MAX_LINE, 0);
    if (ret < 0) {
        printf("Error receiving response\n");
        exit(1);
    }
    printf("Response: %s", response);

    // Close socket
    close(sock);

    return 0;
}