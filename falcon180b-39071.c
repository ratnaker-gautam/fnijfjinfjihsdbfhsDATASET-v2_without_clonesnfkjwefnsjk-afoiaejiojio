//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char *host = "localhost";
    char *username = "anonymous";
    char *password = "yourpasswordhere";
    char buffer[MAX_DATA_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login to FTP server
    sprintf(buffer, "USER %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);
    memset(buffer, 0, MAX_DATA_SIZE);
    recv(sock, buffer, MAX_DATA_SIZE, 0);

    sprintf(buffer, "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);
    memset(buffer, 0, MAX_DATA_SIZE);
    recv(sock, buffer, MAX_DATA_SIZE, 0);

    // Change working directory
    sprintf(buffer, "CWD /\r\n");
    send(sock, buffer, strlen(buffer), 0);
    memset(buffer, 0, MAX_DATA_SIZE);
    recv(sock, buffer, MAX_DATA_SIZE, 0);

    // List files in working directory
    sprintf(buffer, "LIST\r\n");
    send(sock, buffer, strlen(buffer), 0);
    memset(buffer, 0, MAX_DATA_SIZE);
    while (recv(sock, buffer, MAX_DATA_SIZE, 0) > 0) {
        printf("%s", buffer);
        memset(buffer, 0, MAX_DATA_SIZE);
    }

    // Close connection
    close(sock);
    return 0;
}