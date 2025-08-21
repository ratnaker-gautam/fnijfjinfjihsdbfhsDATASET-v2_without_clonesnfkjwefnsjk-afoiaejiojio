//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_LINE 1024

// Function to print the network topology
void print_topology(int sockfd, struct sockaddr_in *servaddr, socklen_t servaddr_len)
{
    // Send a request to the server to get the network topology
    char request[] = "GET_TOPOLOGY";
    sendto(sockfd, request, strlen(request), 0, (struct sockaddr *)servaddr, servaddr_len);

    // Receive the response from the server
    char response[MAX_LINE];
    recvfrom(sockfd, response, MAX_LINE, 0, (struct sockaddr *)servaddr, &servaddr_len);

    // Parse the response and print the network topology
    printf("Network Topology:\n");
    char *token = strtok(response, ";");
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, ";");
    }
}

int main(int argc, char **argv)
{
    // Create a socket for sending and receiving data
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address and port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    // Get the network topology from the server
    print_topology(sockfd, &servaddr, sizeof(servaddr));

    // Close the socket
    close(sockfd);

    return 0;
}