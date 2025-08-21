//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256
#define STOCK_NAME_SIZE 30
#define NUM_STOCKS 5

typedef struct {
    char name[STOCK_NAME_SIZE];
    float price;
} Stock;

Stock stockMarket[NUM_STOCKS];

void *clientHandler(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];
    int read_size;

    // Send current stock information
    send(sock, (char *)stockMarket, sizeof(stockMarket), 0);

    // Receive commands from client
    while ((read_size = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[read_size] = '\0';
        if (strcmp(buffer, "EXIT") == 0) {
            break;
        }
        if (strcmp(buffer, "SHOW") == 0) {
            send(sock, (char *)stockMarket, sizeof(stockMarket), 0);
        } else {
            send(sock, "Invalid command!", 16, 0);
        }
    }

    if (read_size == 0) {
        printf("Client disconnected.\n");
    } else if (read_size == -1) {
        perror("recv failed");
    }

    close(sock);
    free(socket_desc);
    return NULL;
}

void updateStockPrices() {
    // Simulate stock price updates
    for (int i = 0; i < NUM_STOCKS; ++i) {
        stockMarket[i].price += (float)(rand() % 100 + 1) / 100; // Update price by a small random amount
    }
    printf("Stock prices updated.\n");
}

void *priceUpdater(void *arg) {
    while (1) {
        sleep(5); // Update prices every 5 seconds
        updateStockPrices();
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize stock data
    strcpy(stockMarket[0].name, "AAPL");
    stockMarket[0].price = 150.25;
    strcpy(stockMarket[1].name, "GOOGL");
    stockMarket[1].price = 2800.50;
    strcpy(stockMarket[2].name, "AMZN");
    stockMarket[2].price = 3400.65;
    strcpy(stockMarket[3].name, "TSLA");
    stockMarket[3].price = 720.20;
    strcpy(stockMarket[4].name, "MSFT");
    stockMarket[4].price = 300.03;

    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for client connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    pthread_t price_updater_thread;
    pthread_create(&price_updater_thread, NULL, priceUpdater, NULL);
    
    printf("Server is running on port %d...\n", PORT);

    while (1) {
        // Accept incoming client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected: %d\n", new_socket);
        pthread_t client_thread;
        int *new_sock = malloc(1);
        *new_sock = new_socket;
        pthread_create(&client_thread, NULL, clientHandler, (void *)new_sock);
    }

    close(server_fd);
    return 0;
}