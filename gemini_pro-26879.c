//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Prepare to welcome the chatterbox clients!
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    // Craft the communication portal
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed: ");
        exit(1);
    }

    // Define the playground for our chatroom
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the designated address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed: ");
        exit(1);
    }

    // Get ready to greet the chat-loving crowd!
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed: ");
        exit(1);
    }

    while (1) {
        // Awaiting the next eager chatterbox to join the party
        printf("Waiting for a chatty client to grace us with their presence...\n");
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed: ");
            exit(1);
        }

        // Let the chatting commence!
        char buffer[1024];
        printf("Welcome aboard, fellow chatterbox! Let's get this conversation flowing.\n");
        while (1) {
            // Prepare to receive their chatty goodness
            memset(buffer, 0, sizeof(buffer));
            int recv_bytes = recv(client_socket, buffer, sizeof(buffer), 0);
            if (recv_bytes < 0) {
                perror("Receive failed: ");
                exit(1);
            }

            // Handle the chatty client's departure
            if (recv_bytes == 0) {
                printf("Chatty client has bid us farewell. Farewell, fellow wordsmith!\n");
                break;
            }

            // Echo back their chatty words of wisdom
            printf("Chatty client says: %s\n", buffer);
            if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
                perror("Send failed: ");
                exit(1);
            }
        }

        // Once the chat has reached its end, bid farewell
        close(client_socket);
        printf("Chatty client has graced us with their presence no longer. Farewell, friend!\n");
    }

    // When the chatroom becomes a ghost town, bid farewell to the server
    close(server_socket);
    printf("Chat server bids farewell to all. May our conversations forever echo in the halls of the internet!\n");

    return 0;
}