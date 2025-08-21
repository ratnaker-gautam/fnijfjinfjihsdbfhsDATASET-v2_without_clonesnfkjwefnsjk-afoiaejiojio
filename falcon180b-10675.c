//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <errno.h>
#include <pthread.h>

#define MAX_CONNECTIONS 100
#define MAX_DATA_SIZE 1024
#define QOS_THRESHOLD 1000

struct connection {
    int sock;
    struct sockaddr_in addr;
    char data[MAX_DATA_SIZE];
    int data_size;
};

struct connection connections[MAX_CONNECTIONS];
int num_connections = 0;

void *monitor_qos(void *arg) {
    int i;
    int total_connections = 0;
    int good_connections = 0;

    for (i = 0; i < num_connections; i++) {
        if (connections[i].data_size >= QOS_THRESHOLD) {
            good_connections++;
        }
        total_connections++;
    }

    printf("QoS: %d%%\n", ((float)good_connections / total_connections) * 100);
    fflush(stdout);

    sleep(5);
    monitor_qos(NULL);
}

int main() {
    int server_sock;
    struct sockaddr_in server_addr;
    int opt = 1;
    int addrlen = sizeof(server_addr);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    if (bind(server_sock, (struct sockaddr *)&server_addr, addrlen) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port 1234\n");
    fflush(stdout);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, monitor_qos, NULL);

    while (1) {
        int client_sock;
        int addrlen = sizeof(struct sockaddr_in);
        struct sockaddr_in client_addr;

        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addrlen);

        if (client_sock == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (num_connections >= MAX_CONNECTIONS) {
            close(client_sock);
            continue;
        }

        connections[num_connections].sock = client_sock;
        connections[num_connections].addr = client_addr;
        num_connections++;

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        fflush(stdout);
    }

    return 0;
}