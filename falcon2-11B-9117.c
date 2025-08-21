//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    int server_socket, new_socket, valread;
    struct sockaddr_in server_address, client_address;
    char buffer[MAX_BUFFER_SIZE];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(12345);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(server_socket, 5);

    while (1) {
        new_socket = accept(server_socket, (struct sockaddr *)&client_address, (socklen_t*)&valread);
        if (new_socket < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        bzero(buffer, MAX_BUFFER_SIZE);
        valread = recv(new_socket, buffer, MAX_BUFFER_SIZE, 0);
        if (valread < 0) {
            perror("ERROR receiving data");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        bzero(buffer, MAX_BUFFER_SIZE);
        valread = send(new_socket, buffer, strlen(buffer), 0);
        if (valread < 0) {
            perror("ERROR sending data");
            exit(1);
        }

        printf("Sent: %s\n", buffer);

        close(new_socket);
    }

    return 0;
}