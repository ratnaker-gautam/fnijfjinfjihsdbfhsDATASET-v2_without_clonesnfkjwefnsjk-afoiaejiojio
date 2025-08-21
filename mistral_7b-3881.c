//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <ctype.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define WELCOME "Happiness Server\r\n"
#define OK "Status: 200 OK\r\n"
#define CONTENT_TYPE "Content-type: text/html\r\n"
#define HEADER_END "\r\n"
#define END_HTML "<html><head><title>Happy Web</title></head><body><h1>Hello, I'm a Happy Web Server!</h1></body></html>"
#define SMILE ":)\r\n"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int message_size;
    send(client_socket, WELCOME, strlen(WELCOME), 0);

    while ((message_size = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        for (int i = 0; i < message_size; ++i) {
            buffer[i] = toupper((unsigned char)buffer[i]);
        }
        send(client_socket, buffer, message_size, 0);
    }

    if (message_size < 0) {
        perror("recv failed");
        return;
    }

    char *response[] = {OK, CONTENT_TYPE, HEADER_END, END_HTML, SMILE};
    int content_length = strlen(END_HTML);
    send(client_socket, response[0], strlen(response[0]), 0);
    send(client_socket, response[1], strlen(response[1]), 0);
    send(client_socket, response[2], strlen(response[2]), 0);
    send(client_socket, response[3], content_length, 0);
    send(client_socket, response[4], strlen(response[4]), 0);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Prepare the sockaddr_in structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind
    bind(server_socket, (struct sockaddr *)&address, sizeof(address));

    // Listen
    listen(server_socket, 3);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept
        client_socket = accept(server_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        printf("New connection, IP: %s, Port: %d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        handle_client(client_socket);
    }

    return 0;
}