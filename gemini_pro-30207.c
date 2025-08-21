//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: mind-bending
// A Melange of Sockets, Threads, and Paradoxes

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

// Schrodinger's Server and Client
typedef struct Paradox {
    int sockfd;
    char *message;
} Paradox;

// Quantum Entanglement: Threads Communicate
void *server_thread(void *arg) {
    Paradox *paradox = (Paradox *) arg;
    while (1) {
        // Receiving the Uncertainty
        char buffer[256];
        int recv_len = recv(paradox->sockfd, buffer, sizeof(buffer), 0);
        if (recv_len < 0) {
            perror("Server: recv() failed");
            exit(1);
        }

        // Obfuscation: Mutating the Received Message
        for (int i = 0; i < recv_len; i++) {
            if (buffer[i] == '0') {
                buffer[i] = '1';
            } else if (buffer[i] == '1') {
                buffer[i] = '0';
            }
        }

        // Sending the Superposition
        int send_len = send(paradox->sockfd, buffer, recv_len, 0);
        if (send_len < 0) {
            perror("Server: send() failed");
            exit(1);
        }
    }
}

void *client_thread(void *arg) {
    Paradox *paradox = (Paradox *) arg;
    while (1) {
        // Transmitting the Superposition
        int send_len = send(paradox->sockfd, paradox->message, strlen(paradox->message), 0);
        if (send_len < 0) {
            perror("Client: send() failed");
            exit(1);
        }

        // Receiving the Uncertainty
        char buffer[256];
        int recv_len = recv(paradox->sockfd, buffer, sizeof(buffer), 0);
        if (recv_len < 0) {
            perror("Client: recv() failed");
            exit(1);
        }

        // Observation: Decoding the Superposition
        for (int i = 0; i < recv_len; i++) {
            if (buffer[i] == '0') {
                buffer[i] = '1';
            } else if (buffer[i] == '1') {
                buffer[i] = '0';
            }
        }

        // Displaying the Observed Reality
        printf("Client: Received message: %s\n", buffer);
    }
}

int main() {
    // Parallel Universes: Creating Threads
    pthread_t server_thread_id, client_thread_id;
    Paradox paradox = {0, "This is a paradox"};

    // Establishing the Wormhole: Creating the Socket
    paradox.sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (paradox.sockfd < 0) {
        perror("Socket() failed");
        exit(1);
    }

    // Defining the Quantum State: Binding the Socket
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);
    if (bind(paradox.sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Bind() failed");
        exit(1);
    }

    // Interdimensional Gateway: Listening for Connections
    if (listen(paradox.sockfd, 5) < 0) {
        perror("Listen() failed");
        exit(1);
    }

    // Quantum Teleportation: Accepting Connections
    socklen_t clilen = sizeof(serv_addr);
    int newsockfd = accept(paradox.sockfd, (struct sockaddr *) &serv_addr, &clilen);
    if (newsockfd < 0) {
        perror("Accept() failed");
        exit(1);
    }

    // Forking the Schrödinger's Cat: Creating Threads
    pthread_create(&server_thread_id, NULL, server_thread, &paradox);
    pthread_create(&client_thread_id, NULL, client_thread, &paradox);

    // Entanglement Collapse: Joining Threads
    pthread_join(server_thread_id, NULL);
    pthread_join(client_thread_id, NULL);

    // Black Hole: Closing the Socket
    close(newsockfd);
    close(paradox.sockfd);

    // The Great Beyond
    return 0;
}