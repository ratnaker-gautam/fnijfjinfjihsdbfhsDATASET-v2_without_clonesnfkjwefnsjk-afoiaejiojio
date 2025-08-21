//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // 1. Create a socket.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // 2. Set up the server address.
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to the server.
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return 1;
    }

    // 4. Send a request to the server.
    char *request = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        return 1;
    }

    // 5. Receive the response from the server.
    char buffer[4096];
    int nbytes;
    while ((nbytes = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        // 6. Process the response.
        printf("%s", buffer);
    }

    // 7. Close the socket.
    close(sockfd);

    return 0;
}