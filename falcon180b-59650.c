//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, len;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    struct hostent *host_info;

    // Check for correct number of arguments
    if (argc!= 3) {
        printf("Usage: %s <server_address> <username>\n", argv[0]);
        return 1;
    }

    // Convert server address to IP address
    host_info = gethostbyname(argv[1]);
    if (host_info == NULL) {
        printf("Error: Invalid server address\n");
        return 1;
    }

    // Create socket
    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to connect to server\n");
        close(sock);
        return 1;
    }

    // Send username
    sprintf(buffer, "USER %s\r\n", argv[2]);
    send(sock, buffer, strlen(buffer), 0);

    // Receive server response
    memset(buffer, 0, BUFFER_SIZE);
    len = recv(sock, buffer, BUFFER_SIZE, 0);
    if (len <= 0) {
        printf("Error: Failed to receive server response\n");
        close(sock);
        return 1;
    }

    printf("Server response: %s", buffer);

    // Close socket
    close(sock);

    return 0;
}