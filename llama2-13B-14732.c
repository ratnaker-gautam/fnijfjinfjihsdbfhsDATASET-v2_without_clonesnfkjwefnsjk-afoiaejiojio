//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    socklen_t address_len = sizeof(server_addr);
    char buffer[1024];

    // Introspecting the socket creation process...
    printf("Creating socket...\n");
    socket(AF_INET, SOCK_STREAM, 0);
    printf("Socket created successfully! (%d)\n", sock);

    // Setting up the server address...
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Introspecting the server address setup...
    printf("Setting up server address...\n");
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket to the address and port...
    printf("Binding socket to address and port...\n");
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Introspecting the socket binding process...
    printf("Socket bound successfully! (%d)\n", sock);

    // Listening for incoming connections...
    printf("Listening for incoming connections...\n");
    listen(sock, 3);

    // Introspecting the socket listening process...
    printf("Socket listening successfully! (%d)\n", sock);

    // Accepting an incoming connection...
    int client_sock = accept(sock, NULL, NULL);

    // Introspecting the incoming connection acceptance process...
    printf("Accepting incoming connection...\n");
    client_sock = accept(sock, NULL, NULL);

    // Reading data from the client...
    printf("Reading data from client...\n");
    read(client_sock, buffer, 1024);

    // Introspecting the data reading process...
    printf("Reading data successfully! (%s)\n", buffer);

    // Writing data to the client...
    printf("Writing data to client...\n");
    write(client_sock, "Hello, client!", 13);

    // Introspecting the data writing process...
    printf("Writing data successfully! (%s)\n", buffer);

    // Closing the socket...
    printf("Closing socket...\n");
    close(sock);

    // Introspecting the socket closing process...
    printf("Socket closed successfully! (%d)\n", sock);

    return 0;
}