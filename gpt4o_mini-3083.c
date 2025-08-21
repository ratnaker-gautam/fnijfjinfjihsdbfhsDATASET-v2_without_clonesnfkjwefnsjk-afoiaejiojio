//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

// Here we go, the server is ready to make your day brighter!
void make_your_day(const char *message, int sock) {
    char buffer[BUF_SIZE];
    snprintf(buffer, sizeof(buffer), "✨✨ Your server says: %s ✨✨", message);
    
    send(sock, buffer, strlen(buffer), 0);
}

// The client will try to impress us with his message
void client_action() {
    int sock = 0, valread;
    struct sockaddr_in serv_addr;
    char *hello = "Yo Server, what's cooking?";
    char buffer[BUF_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("👻 Socket creation error! 👻\n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary format
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("😱 Invalid address/ Address not supported 😱\n");
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("🚧 Connection Failed 🚧\n");
        return;
    }
    
    // Send our charming message to the server
    send(sock, hello, strlen(hello), 0);
    printf("📬 Sent: %s\n", hello);
    
    // Read the server's delightful response
    valread = read(sock, buffer, BUF_SIZE);
    printf("📫 Received: %s\n", buffer);

    close(sock);
}

// Our cheeky server that delivers laughter with every connection!
void server_action() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("🥴 Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("🙄 Set socket options failed");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("🔒 Bind failed");
        exit(EXIT_FAILURE);
    }

    // Let's start listening for incoming connections!
    if (listen(server_fd, 3) < 0) {
        perror("🛑 Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("🎉 Server is waiting for a connection... 🎉\n");

    while (1) {
        // Accepting an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("🔍 Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("🎊 Connection established with a new client! 🎊\n");
        
        make_your_day("Keep smiling, you're awesome!", new_socket);
        close(new_socket);
        printf("👋 Disconnected from client. Goodbye for now! 👋\n");
    }
}

// A fun twist to our main function: It decides the fate!
int main(void) {
    if (fork() == 0) {
        // Child process, be our lively server
        server_action();
    } else {
        // Parent process, member of the client club
        sleep(1); // Let the server get ready in peace
        client_action();
    }

    return 0;
}