//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    // Set up the address structure
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(12345);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("Error: Failed to connect to server\n");
        return 1;
    }

    // Send a request
    char request[] = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) == -1) {
        printf("Error: Failed to send request\n");
        return 1;
    }

    // Receive a response
    char response[1024];
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        printf("Error: Failed to receive response\n");
        return 1;
    }

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}