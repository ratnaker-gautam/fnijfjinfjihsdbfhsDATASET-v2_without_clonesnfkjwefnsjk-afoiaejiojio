//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

const char *fortunes[] = {
    "You will find great fortune today.",
    "A thrilling time is in your near future.",
    "Your hard work will soon pay off.",
    "Happiness will be a key ingredient in your life.",
    "Expect the best and it will come to you.",
    "A friend will bring you good fortune.",
    "Be open to new adventures.",
    "You are destined for greatness.",
    "A surprise awaits you.",
    "Your creativity will lead you to success."
};

void handleClient(int client_socket) {
    int fortune_index = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));
    const char *fortune = fortunes[fortune_index];

    send(client_socket, fortune, strlen(fortune) + 1, 0);
    close(client_socket);
}

int main() {
    srand(time(NULL));
    
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Fortune Teller Server is up and running on port %d.\n", PORT);

    while (1) {
        client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (client_socket < 0) {
            perror("accept failed");
            continue;
        }

        printf("Client connected.\n");
        handleClient(client_socket);
        printf("Client served and disconnected.\n");
    }

    close(server_fd);
    return 0;
}