//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 100
#define MAX_HOSTS 100

struct host_info {
    char *ip;
    int port;
    int sockfd;
};

struct thread_args {
    struct host_info *host_info;
    int thread_id;
};

void *thread_func(void *args) {
    struct thread_args *thread_args = (struct thread_args *)args;
    struct host_info *host_info = thread_args->host_info;
    int thread_id = thread_args->thread_id;

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the host
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(host_info->port);
    server_addr.sin_addr.s_addr = inet_addr(host_info->ip);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send a message to the host
    char *message = "Hello from thread ";
    char thread_id_str[10];
    sprintf(thread_id_str, "%d", thread_id);
    strcat(message, thread_id_str);

    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the host
    char buffer[100];
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the message received from the host
    printf("Thread %d received message: %s\n", thread_id, buffer);

    // Close the socket
    close(sockfd);

    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <host_file> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Read the host file
    FILE *host_file = fopen(argv[1], "r");
    if (host_file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[100];
    int num_hosts = 0;
    while (fgets(line, sizeof(line), host_file)) {
        num_hosts++;
    }

    rewind(host_file);

    struct host_info *host_info = malloc(sizeof(struct host_info) * num_hosts);
    int i = 0;
    while (fgets(line, sizeof(line), host_file)) {
        char *ip = strtok(line, ":");
        char *port = strtok(NULL, ":");
        host_info[i].ip = strdup(ip);
        host_info[i].port = atoi(port);
        i++;
    }

    fclose(host_file);

    // Create a thread pool
    pthread_t thread_pool[MAX_THREADS];
    int thread_count = 0;

    // Create a thread for each host
    for (i = 0; i < num_hosts; i++) {
        struct thread_args *thread_args = malloc(sizeof(struct thread_args));
        thread_args->host_info = &host_info[i];
        thread_args->thread_id = thread_count;

        if (pthread_create(&thread_pool[thread_count], NULL, thread_func, thread_args) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }

        thread_count++;
    }

    // Wait for all threads to finish
    for (i = 0; i < thread_count; i++) {
        if (pthread_join(thread_pool[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    // Free the host info
    for (i = 0; i < num_hosts; i++) {
        free(host_info[i].ip);
    }
    free(host_info);

    return 0;
}