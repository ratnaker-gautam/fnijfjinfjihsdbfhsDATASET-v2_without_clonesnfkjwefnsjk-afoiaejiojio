//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 256

struct phone_book {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

int main() {
    int sock, cli_sock;
    struct phone_book entry;
    struct sockaddr_in server_addr, cli_addr;
    socklen_t client_len = sizeof(cli_addr);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr *)&cli_addr, &client_len);
        if (cli_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the request from the client
        read(cli_sock, buffer, 256);

        // Parse the request and add the entry to the phone book
        if (sscanf(buffer, "ADD %255s %255s", entry.name, entry.phone) == 2) {
            // Add the entry to the phone book
            printf("Adding entry: %s %s\n", entry.name, entry.phone);
            // Send the response back to the client
            send(cli_sock, "OK\n", 3, 0);
        } else {
            printf("Invalid request\n");
            close(cli_sock);
        }

        // Close the connection
        close(cli_sock);
    }

    return 0;
}