//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Function to calculate the entropy of a given string
double calculateEntropy(char *str) {
    int len = strlen(str);
    int freq[256] = {0};

    // Calculate the frequency of each character in the string
    for (int i = 0; i < len; i++) {
        freq[str[i]]++;
    }

    // Calculate the entropy of the string
    double entropy = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            double p = (double)freq[i] / len;
            entropy -= p * log2(p);
        }
    }

    return entropy;
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the client
    char buffer[1024];
    int n = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Calculate the entropy of the message
    double entropy = calculateEntropy(buffer);

    // Send the entropy back to the client
    char entropy_str[100];
    sprintf(entropy_str, "%f", entropy);
    n = send(client_sockfd, entropy_str, strlen(entropy_str), 0);
    if (n == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the sockets
    close(client_sockfd);
    close(sockfd);

    return 0;
}