//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_THREADS 10
#define MAX_PORTS 100
#define BUFFER_SIZE 1024

int port_list[MAX_PORTS];
int num_ports = 0;
int max_threads = MAX_THREADS;
int thread_index = 0;

void *thread_function(void *arg);

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    char *ip = argv[1];
    int ip_addr = inet_addr(ip);

    if (ip_addr == INADDR_NONE) {
        printf("Invalid IP address\n");
        return 1;
    }

    printf("Scanning %s...\n", ip);

    int i = 1;
    while (i <= 65535) {
        if (num_ports >= MAX_PORTS) {
            printf("Max number of ports reached\n");
            break;
        }

        if (i == 80 || i == 443 || i == 22) {
            port_list[num_ports++] = i;
        }

        i++;
    }

    if (num_ports == 0) {
        printf("No open ports found\n");
        return 1;
    }

    pthread_t threads[max_threads];

    for (int j = 0; j < max_threads; j++) {
        pthread_create(&threads[j], NULL, thread_function, (void *)&port_list[thread_index]);
        thread_index += num_ports / max_threads;
    }

    for (int j = 0; j < max_threads; j++) {
        pthread_join(threads[j], NULL);
    }

    return 0;
}

void *thread_function(void *arg) {
    int *port_list = arg;
    int num_ports = 0;

    while (port_list[num_ports]!= 0) {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port_list[num_ports]);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
            printf("Port %d is open\n", port_list[num_ports]);
        } else {
            printf("Port %d is closed\n", port_list[num_ports]);
        }

        close(sockfd);
        num_ports++;
    }

    return NULL;
}