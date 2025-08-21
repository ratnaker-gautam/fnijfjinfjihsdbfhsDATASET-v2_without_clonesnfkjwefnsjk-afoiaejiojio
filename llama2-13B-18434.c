//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

#define MAX_NAME_LEN 20
#define MAX_PHONE_NUMBER_LEN 20
#define MAX_MESSAGE_LEN 100

struct phone_book {
    char name[MAX_NAME_LEN];
    char phone_number[MAX_PHONE_NUMBER_LEN];
};

int main() {
    int sock, client_sock;
    struct phone_book phone_book[10];
    char message[MAX_MESSAGE_LEN];
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Initialize phone book
    for (int i = 0; i < 10; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Listen for incoming connections
    listen(sock, 3);

    while (1) {
        // Accept incoming connection
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        // Read name and phone number from client
        printf("Enter name: ");
        fgets(phone_book[0].name, MAX_NAME_LEN, stdin);
        printf("Enter phone number: ");
        fgets(phone_book[0].phone_number, MAX_PHONE_NUMBER_LEN, stdin);

        // Send name and phone number to all clients
        sendto(sock, phone_book[0].name, strlen(phone_book[0].name), 0, (struct sockaddr *)&client_sock, sizeof(client_sock));
        sendto(sock, phone_book[0].phone_number, strlen(phone_book[0].phone_number), 0, (struct sockaddr *)&client_sock, sizeof(client_sock));

        // Receive messages from clients
        while (1) {
            recvfrom(sock, message, MAX_MESSAGE_LEN, 0, (struct sockaddr *)&client_sock, &client_sock);
            if (message[0] == '\0') {
                break;
            }
            printf("Received message from %s: %s\n", phone_book[0].name, message);
        }

        // Close connection
        close(client_sock);
    }

    return 0;
}