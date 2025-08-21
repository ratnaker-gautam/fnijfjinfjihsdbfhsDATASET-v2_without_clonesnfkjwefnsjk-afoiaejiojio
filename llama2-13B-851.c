//LLAMA2-13B DATASET v1.0 Category: Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SHM_KEY 0xdeadbeef
#define SEM_KEY 0xcafebabe

#define MAX_CLIENTS 100
#define MAX_MESSAGE_LEN 1024

struct client_t {
    int sock;
    char name[100];
    char message[1024];
};

struct shm_t {
    int shmid;
    char *ipc_addr;
};

struct sem_t {
    int semid;
    int count;
};

void *create_shm(size_t size) {
    int shmid = shmget(SHM_KEY, size, IPC_CREAT | 0600);
    if (shmid < 0) {
        perror("shmget() failed");
        exit(EXIT_FAILURE);
    }
    return mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, shmid, 0);
}

void *create_sem(int initial_count) {
    int semid = semget(SEM_KEY, 0, initial_count);
    if (semid < 0) {
        perror("semget() failed");
        exit(EXIT_FAILURE);
    }
    return mmap(NULL, sizeof(struct sem_t), PROT_READ | PROT_WRITE, MAP_PRIVATE, semid, 0);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    struct client_t *clients = calloc(MAX_CLIENTS, sizeof(struct client_t));
    if (!clients) {
        perror("calloc() failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(EXIT_FAILURE);
        }

        struct client_t *client = calloc(1, sizeof(struct client_t));
        if (!client) {
            perror("calloc() failed");
            exit(EXIT_FAILURE);
        }

        client->sock = client_sock;
        client->name[0] = '\0';

        // receive message from client
        recv(client_sock, client->message, MAX_MESSAGE_LEN, 0);

        // send message to all other clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sock != client_sock) {
                send(clients[i].sock, client->message, MAX_MESSAGE_LEN, 0);
            }
        }

        // free client struct
        free(client);
    }

    return 0;
}