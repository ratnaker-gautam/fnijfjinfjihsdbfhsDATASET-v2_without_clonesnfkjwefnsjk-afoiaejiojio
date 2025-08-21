//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // First, let's create a happy client.
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("Can't create a happy client!");
        return -1;
    }

    // Now, let's find a joyful server to connect to.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        perror("Can't find a joyful server!");
        return -1;
    }

    // Let's knock on the server's door!
    if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Can't knock on the server's door!");
        return -1;
    }

    // Hooray! We're connected! Let's send a cheerful message.
    char message[MAX_BUFFER_SIZE] = "Hello from a happy client!";
    if (send(client_socket, message, strlen(message), 0) < 0) {
        perror("Can't send a cheerful message!");
        return -1;
    }

    // Let's listen for a merry reply from the server.
    char reply[MAX_BUFFER_SIZE];
    memset(reply, 0, sizeof(reply));
    if (recv(client_socket, reply, sizeof(reply), 0) < 0) {
        perror("Can't receive a merry reply!");
        return -1;
    }

    // Yay! We got a reply! Let's share the happiness.
    printf("Server says: %s\n", reply);

    // Time to say farewell.
    close(client_socket);
    return 0;
}