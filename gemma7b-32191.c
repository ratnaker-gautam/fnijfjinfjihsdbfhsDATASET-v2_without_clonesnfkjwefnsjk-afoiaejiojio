//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SERVER_PORT 8080

// Define the structure of a stock market data packet
typedef struct StockMarketDataPacket {
    char symbol[20];
    double currentPrice;
    double previousPrice;
    double change;
    double percentageChange;
} StockMarketDataPacket;

// Function to get the stock market data from the server
StockMarketDataPacket getStockMarketData(char* symbol) {
    int sockfd, n, port = SERVER_PORT;
    struct sockaddr_in serverAddr;
    struct StockMarketDataPacket dataPacket;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    serverAddr.sin_port = htons(port);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    // Send the symbol to the server
    write(sockfd, symbol, sizeof(symbol));

    // Receive the data packet from the server
    n = read(sockfd, &dataPacket, sizeof(StockMarketDataPacket));

    close(sockfd);

    return dataPacket;
}

int main() {
    // Get the stock market data for a given symbol
    StockMarketDataPacket dataPacket = getStockMarketData("AAPL");

    // Print the stock market data
    printf("Symbol: %s\n", dataPacket.symbol);
    printf("Current Price: %.2lf\n", dataPacket.currentPrice);
    printf("Previous Price: %.2lf\n", dataPacket.previousPrice);
    printf("Change: %.2lf\n", dataPacket.change);
    printf("Percentage Change: %.2lf%% \n", dataPacket.percentageChange);

    return 0;
}