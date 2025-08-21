//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send USER command
    sprintf(buffer, "USER %s\r\n", getlogin());
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        printf("Error sending USER command\n");
        exit(1);
    }

    // Read server response
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        printf("Error reading server response\n");
        exit(1);
    }
    buffer[n] = '\0';
    printf("Server response: %s", buffer);

    // Send PASS command
    sprintf(buffer, "PASS %s\r\n", getlogin());
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        printf("Error sending PASS command\n");
        exit(1);
    }

    // Read server response
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        printf("Error reading server response\n");
        exit(1);
    }
    buffer[n] = '\0';
    printf("Server response: %s", buffer);

    // Send LIST command
    sprintf(buffer, "LIST\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        printf("Error sending LIST command\n");
        exit(1);
    }

    // Read server response
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        printf("Error reading server response\n");
        exit(1);
    }
    buffer[n] = '\0';
    printf("Server response: %s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}