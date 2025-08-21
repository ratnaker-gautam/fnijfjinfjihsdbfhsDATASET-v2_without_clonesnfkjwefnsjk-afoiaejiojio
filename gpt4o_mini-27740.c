//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

typedef struct {
    char item[50];
    double highestBid;
    char highestBidder[50];
} AuctionItem;

void handleClient(int client_socket, AuctionItem *auctionItem) {
    char buffer[BUFFER_SIZE];
    int bytesRead;

    while ((bytesRead = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytesRead] = '\0';
        double bid = atof(buffer);
        
        if (bid > auctionItem->highestBid) {
            auctionItem->highestBid = bid;
            snprintf(auctionItem->highestBidder, sizeof(auctionItem->highestBidder), "Bidder %d", client_socket);
            printf("New bid received: %.2f from %s\n", bid, auctionItem->highestBidder);
            snprintf(buffer, sizeof(buffer), "Bid accepted: %.2f", bid);
        } else {
            snprintf(buffer, sizeof(buffer), "Bid rejected. Current highest bid is %.2f", auctionItem->highestBid);
        }
        write(client_socket, buffer, strlen(buffer));
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    AuctionItem auctionItem;
    strncpy(auctionItem.item, "Antique Vase", sizeof(auctionItem.item));
    auctionItem.highestBid = 0.0;
    snprintf(auctionItem.highestBidder, sizeof(auctionItem.highestBidder), "None");

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed.");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed.");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed.");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Auction server is running on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Client acceptance failed.");
            continue;
        }
        
        printf("Client connected: %d\n", client_socket);
        handleClient(client_socket, &auctionItem);
    }

    close(server_socket);
    return 0;
}