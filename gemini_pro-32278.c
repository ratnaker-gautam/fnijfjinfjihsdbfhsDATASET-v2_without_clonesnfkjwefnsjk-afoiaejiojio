//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: grateful
// Expressing our heartfelt gratitude for the extraordinary IMAP protocol!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Let's embrace the world of IMAP!
#define IMAP_PORT 143
#define BUF_SIZE 1024

// Welcome to our humble abode, dear IMAP server!
int main(int argc, char **argv) {
    // Get ready to shake hands with the server
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(1);
    }

    // Establish the connection - let's make it a warm embrace
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Exchange greetings with our gracious host
    char buf[BUF_SIZE];
    memset(buf, 0, BUF_SIZE);
    if (recv(sockfd, buf, BUF_SIZE, 0) < 0) {
        perror("Receive failed");
        exit(1);
    }
    printf("%s", buf);

    // Send our heartfelt request
    const char *request = "A01 CAPABILITY\r\n";
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("Send failed");
        exit(1);
    }

    // Receive the server's capabilities
    memset(buf, 0, BUF_SIZE);
    if (recv(sockfd, buf, BUF_SIZE, 0) < 0) {
        perror("Receive failed");
        exit(1);
    }
    printf("%s", buf);

    // Gracefully bid farewell to the server
    const char *quit = "A01 QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("Send failed");
        exit(1);
    }

    // Close the connection with a warm handshake
    close(sockfd);

    return 0;
}