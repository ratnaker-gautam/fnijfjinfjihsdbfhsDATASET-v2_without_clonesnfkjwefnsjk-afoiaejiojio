//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 1024
#define MAX_HOSTS 1024
#define MAX_PORTS 65536

typedef struct {
    char *host;
    int port;
    int status;
} host_port_t;

typedef struct {
    int num_hosts;
    host_port_t hosts[MAX_HOSTS];
    pthread_t threads[MAX_THREADS];
    sem_t semaphore;
} network_mapper_t;

// Helper functions
void *thread_function(void *arg);
int is_host_reachable(const char *host, int port);

// Main function
int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <host> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *host = argv[1];
    int port = atoi(argv[2]);

    // Initialize the network mapper
    network_mapper_t *mapper = malloc(sizeof(network_mapper_t));
    memset(mapper, 0, sizeof(network_mapper_t));
    sem_init(&mapper->semaphore, 0, 1);

    // Add the host and port to the list of hosts and ports to be scanned
    mapper->hosts[0].host = strdup(host);
    mapper->hosts[0].port = port;
    mapper->num_hosts = 1;

    // Create the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&mapper->threads[i], NULL, thread_function, mapper);
    }

    // Wait for the threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(mapper->threads[i], NULL);
    }

    // Print the results
    for (int i = 0; i < mapper->num_hosts; i++) {
        printf("%s:%d %s\n", mapper->hosts[i].host, mapper->hosts[i].port, mapper->hosts[i].status == 0 ? "reachable" : "unreachable");
    }

    // Free the memory
    for (int i = 0; i < mapper->num_hosts; i++) {
        free(mapper->hosts[i].host);
    }
    free(mapper);

    return EXIT_SUCCESS;
}

// Thread function
void *thread_function(void *arg) {
    network_mapper_t *mapper = (network_mapper_t *) arg;

    while (1) {
        sem_wait(&mapper->semaphore);

        if (mapper->num_hosts == 0) {
            sem_post(&mapper->semaphore);
            break;
        }

        // Get the host and port from the list
        host_port_t host_port = mapper->hosts[mapper->num_hosts - 1];
        mapper->num_hosts--;

        sem_post(&mapper->semaphore);

        // Check if the host is reachable
        host_port.status = is_host_reachable(host_port.host, host_port.port);
    }

    return NULL;
}

// Check if a host is reachable
int is_host_reachable(const char *host, int port) {
    struct sockaddr_in addr;
    int sockfd;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Set the address
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return -1;
    }

    // Connect to the host
    if (connect(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        close(sockfd);
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}