//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct phone_book {
    char name[50];
    char number[20];
};

int main() {
    int sock, client_sock;
    struct phone_book entry;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        // Read the phone book entry from the client
        printf("Client sending entry...\n");
        read(client_sock, &entry, sizeof(entry));
        printf("Received entry: %s %s\n", entry.name, entry.number);

        // Add the entry to the phone book
        struct phone_book *phone_book = (struct phone_book *)malloc(sizeof(struct phone_book));
        strcpy(phone_book->name, entry.name);
        strcpy(phone_book->number, entry.number);
        printf("Added entry to phone book: %s %s\n", phone_book->name, phone_book->number);

        // Send the phone book back to the client
        printf("Sending phone book to client...\n");
        write(client_sock, phone_book, sizeof(struct phone_book));

        // Free the phone book memory
        free(phone_book);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}