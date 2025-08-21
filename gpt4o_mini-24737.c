//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 80

// A love letter sent through bytes and packets.
void writeLoveLetter(const char *url) {
    printf("My dear, as I embark upon this journey to %s...\n", url);
    printf("I will weave my words into the fabric of HTTP, reaching across the vast web of love.\n");
}

void beginTheDance(const char *url) {
    int sockfd;
    struct sockaddr_in server_addr;
    char request[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Example: example.com

    // Establish a connection
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Crafting the request
    snprintf(request, sizeof(request), 
        "GET / HTTP/1.1\r\n"
        "Host: example.com\r\n"
        "Connection: close\r\n\r\n");

    writeLoveLetter(url);
    printf("Sending my heartfelt request...\n");
    
    // Send the request
    send(sockfd, request, strlen(request), 0);
    
    printf("Waiting for a tender reply...\n");

    // Receiving response
    while (recv(sockfd, response, sizeof(response) - 1, 0) > 0) {
        response[BUFFER_SIZE - 1] = '\0'; // Null-terminate
        printf("%s", response);
    }

    printf("My dear, the server has whispered back...\n");

    // Close the socket and bid farewell
    close(sockfd);
    printf("The dance is over, but my love will remain.\n");
}

int main() {
    const char *url = "http://example.com";
    printf("As the sun sets on another day, I ponder...\n");
    printf("Can my heart reach yours through the vast ether of the internet?\n\n");

    beginTheDance(url);
    
    printf("Forever yours,\n");
    printf("The Intrepid HTTP Client\n");

    return 0;
}