//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>
#include <sys/mman.h>
#include <sys/shm.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[BUFFER_SIZE];
    int shmid, size;
    char *shm;
    struct {
        int num_clients;
        int max_clients;
    } data;

    // Initialize shared memory
    shmid = shmget(IPC_PRIVATE, sizeof(data), IPC_CREAT | 0644);
    if (shmid < 0) {
        perror("shmget() failed");
        exit(1);
    }
    shm = mmap(NULL, sizeof(data), PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
    if (shm == MAP_FAILED) {
        perror("mmap() failed");
        exit(1);
    }
    data.num_clients = 0;
    data.max_clients = MAX_CLIENTS;

    // Initialize socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Bind server socket
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(1);
    }

    // Accept and handle incoming connections
    while (1) {
        client_len = sizeof(client);
        client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(1);
        }
        printf("Client connected: %s\n", inet_ntoa(client.sin_addr));

        // Handle client connection
        while (1) {
            read(client_sock, buffer, BUFFER_SIZE);
            if (strcmp(buffer, "QUIT") == 0) {
                break;
            }
            write(client_sock, "Hello, client!", 13);
        }

        // Decrement num_clients and check if we reached max_clients
        data.num_clients--;
        if (data.num_clients == 0) {
            break;
        }
    }

    // Close socket and shared memory
    close(sock);
    munmap(shm, sizeof(data));
    shmctl(shmid, IPC_RMID, 0);
    return 0;
}