//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define POP3_PORT 110
#define MAX_BUFF 512

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return -1;
    }

    char *hostname = argv[1];
    struct sockaddr_in server_address;

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return -1;
    }

    // Connect to the server
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(POP3_PORT);
    if (inet_aton(hostname, &server_address.sin_addr) == 0) {
        perror("inet_aton");
        close(sock);
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("connect");
        close(sock);
        return -1;
    }

    // Receive welcome message
    char buff[MAX_BUFF];
    int bytes_received = recv(sock, buff, MAX_BUFF, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(sock);
        return -1;
    }

    printf("%s", buff);

    // Send USER command
    memset(buff, 0, sizeof(buff));
    strcpy(buff, "USER username\r\n");
    if (send(sock, buff, strlen(buff), 0) == -1) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive USER response
    bytes_received = recv(sock, buff, MAX_BUFF, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(sock);
        return -1;
    }

    printf("%s", buff);

    // Send PASS command
    memset(buff, 0, sizeof(buff));
    strcpy(buff, "PASS password\r\n");
    if (send(sock, buff, strlen(buff), 0) == -1) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive PASS response
    bytes_received = recv(sock, buff, MAX_BUFF, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(sock);
        return -1;
    }

    printf("%s", buff);

    // Send LIST command
    memset(buff, 0, sizeof(buff));
    strcpy(buff, "LIST\r\n");
    if (send(sock, buff, strlen(buff), 0) == -1) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive LIST response
    bytes_received = recv(sock, buff, MAX_BUFF, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(sock);
        return -1;
    }

    printf("%s", buff);

    // Send RETR command
    memset(buff, 0, sizeof(buff));
    strcpy(buff, "RETR 1\r\n");
    if (send(sock, buff, strlen(buff), 0) == -1) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive RETR response
    bytes_received = recv(sock, buff, MAX_BUFF, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(sock);
        return -1;
    }

    printf("%s", buff);

    // Send QUIT command
    memset(buff, 0, sizeof(buff));
    strcpy(buff, "QUIT\r\n");
    if (send(sock, buff, strlen(buff), 0) == -1) {
        perror("send");
        close(sock);
        return -1;
    }

    // Close the socket
    close(sock);
    return 0;
}