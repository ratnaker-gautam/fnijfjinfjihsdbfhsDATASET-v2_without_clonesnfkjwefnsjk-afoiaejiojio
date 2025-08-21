//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5

char item[50] = "Antique Vase";
float highestBid = 0.0;
int highestBidder = -1;

void handleClient(int newSocket) {
    float bid;
    recv(newSocket, &bid, sizeof(bid), 0);
    
    if (bid > highestBid) {
        highestBid = bid;
        highestBidder = newSocket;
        printf("New highest bid: %.2f from socket %d\n", highestBid, newSocket);
        
        // Notify all clients about the new highest bid
        // Send message to highest bidder
        send(newSocket, "Bid accepted.\n", strlen("Bid accepted.\n"), 0);
    } else {
        send(newSocket, "Bid rejected.\n", strlen("Bid rejected.\n"), 0);
    }

    close(newSocket);
}

int main() {
    int server_fd, newSocket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Auction server started. Auctioning item: %s\n", item);

    while (1) {
        newSocket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (newSocket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Client connected\n");

        handleClient(newSocket);
    }

    return 0;
}