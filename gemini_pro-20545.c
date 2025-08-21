//GEMINI-pro DATASET v1.0 Category: Networking ; Style: relaxed
// Let's get our network groove on with this funky server-client pair!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Server: the host with the most!
void *server() {
    // Open a socket, the gateway to communication.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed. Better luck next time!\n");
        return NULL;
    }

    // Set up the server's address and port.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server's address.
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed. Looks like someone's already groovin' on that port!\n");
        return NULL;
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) < 0) {
        printf("Listen failed. Patience is a virtue, but not for network connections!\n");
        return NULL;
    }

    printf("Server's up and jammin'! Waiting for clients to show off their moves.\n");

    // Wait for a client to connect.
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd < 0) {
        printf("Accept failed. Looks like the connection got lost in the shuffle!\n");
        return NULL;
    }

    // Read the message from the client.
    char message[1024];
    int read_len = read(client_sockfd, message, 1024);
    if (read_len < 0) {
        printf("Read failed. Looks like the message got lost in translation!\n");
        return NULL;
    }

    // Print the message from the client.
    printf("Client says: %s\n", message);

    // Send a response to the client.
    char response[] = "Got your message, groove me baby!";
    int write_len = write(client_sockfd, response, strlen(response));
    if (write_len < 0) {
        printf("Write failed. Looks like our response got stuck in the pipeline!\n");
        return NULL;
    }

    // Close the client socket.
    close(client_sockfd);

    // Close the server socket.
    close(sockfd);

    return NULL;
}

// Client: let's connect and get down!
void *client() {
    // Open a socket, our connection to the server.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed. Time to rewire our connection!\n");
        return NULL;
    }

    // Set up the server's address and port.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server.
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connect failed. Looks like our connection got lost in the shuffle!\n");
        return NULL;
    }

    // Send a message to the server.
    char message[] = "Hey server, let's dance!";
    int write_len = write(sockfd, message, strlen(message));
    if (write_len < 0) {
        printf("Write failed. Looks like our message got stuck in the pipeline!\n");
        return NULL;
    }

    // Read the response from the server.
    char response[1024];
    int read_len = read(sockfd, response, 1024);
    if (read_len < 0) {
        printf("Read failed. Looks like the server's response got lost in translation!\n");
        return NULL;
    }

    // Print the response from the server.
    printf("Server says: %s\n", response);

    // Close the client socket.
    close(sockfd);

    return NULL;
}

// Let the party begin!
int main() {
    // Spawn a dedicated thread for the server.
    pthread_t server_thread;
    pthread_create(&server_thread, NULL, server, NULL);

    // Let the main thread act as the client. Way to multitask!
    client();

    // Wait for the server thread to finish.
    pthread_join(server_thread, NULL);

    return 0;
}