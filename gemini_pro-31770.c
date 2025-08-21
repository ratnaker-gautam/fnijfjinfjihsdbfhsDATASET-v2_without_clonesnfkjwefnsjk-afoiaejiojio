//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Let's set up our server!
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Oops! We couldn't open the server socket. :(\n");
        return 1;
    }
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);
    int bind_result = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (bind_result == -1) {
        printf("Oh no! We couldn't bind the server socket. :(\n");
        return 1;
    }
    int listen_result = listen(server_socket, 5);
    if (listen_result == -1) {
        printf("Oops! We couldn't listen for incoming connections. :(\n");
        return 1;
    }

    // Now, let's wait for a client to connect!
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
        printf("Oh dear! We couldn't accept the client connection. :(\n");
        return 1;
    }
    printf("Yay! A client has connected. Let's chat! :)\n");

    // Time to exchange messages with our newfound friend!
    char received_buffer[1024];
    char send_buffer[1024];
    while (1) {
        int receive_result = recv(client_socket, received_buffer, sizeof(received_buffer), 0);
        if (receive_result == -1) {
            printf("Oh no! We couldn't receive a message from the client. :(\n");
            break;
        } else if (receive_result == 0) {
            printf("The client has disconnected. Bye-bye! :(\n");
            break;
        }
        printf("Client says: %s\n", received_buffer);

        // Let's reply with a cheerful message!
        sprintf(send_buffer, "Hello from the server! You said: %s", received_buffer);
        int send_result = send(client_socket, send_buffer, strlen(send_buffer), 0);
        if (send_result == -1) {
            printf("Oops! We couldn't send a message to the client. :(\n");
            break;
        }
    }

    // Time to say goodbye!
    close(client_socket);
    close(server_socket);
    printf("Goodbye! It was fun chatting with you. :)\n");
    return 0;
}