//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

struct weather_data {
    char city[50];
    int temperature;
    int humidity;
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for clients...\n");

    struct weather_data data;
    char buffer[BUFFER_SIZE];
    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("New client connected from %s\n", inet_ntoa(server_addr.sin_addr));

        while (read(client_sock, buffer, BUFFER_SIZE) > 0) {
            char *message = buffer;
            if (sscanf(message, "%s %d %d", data.city, &data.temperature, &data.humidity) == 3) {
                printf("Client %s: %d/%d\n", data.city, data.temperature, data.humidity);
                // Simulate weather data and send it back to the client
                data.temperature = (data.temperature + 1) % 10;
                data.humidity = (data.humidity + 1) % 10;
                printf("Server: %d/%d\n", data.temperature, data.humidity);
                send(client_sock, buffer, BUFFER_SIZE, 0);
            } else {
                printf("Invalid message from client\n");
            }
        }

        close(client_sock);
    }

    return 0;
}