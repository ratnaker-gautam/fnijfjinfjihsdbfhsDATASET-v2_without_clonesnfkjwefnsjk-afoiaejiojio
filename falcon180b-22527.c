//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_PORTS 65535
#define PORT_RANGE_SIZE 1024
#define THREAD_NUM 10
#define THREAD_STACK_SIZE (1024 * 1024)

typedef struct {
    int thread_id;
    int start_port;
    int end_port;
} thread_data_t;

void *port_scanner_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int start_port = data->start_port;
    int end_port = data->end_port;

    for (int i = start_port; i <= end_port; i++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(i);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == 0) {
            printf("Port %d is open\n", i);
            close(sock);
        } else {
            printf("Port %d is closed\n", i);
        }
    }

    return NULL;
}

int main() {
    int num_threads = THREAD_NUM;
    pthread_t threads[THREAD_NUM];
    thread_data_t data[THREAD_NUM];

    for (int i = 0; i < num_threads; i++) {
        int start_port = i * MAX_PORTS / num_threads;
        int end_port = (i + 1) * MAX_PORTS / num_threads - 1;

        if (i == num_threads - 1) {
            end_port = MAX_PORTS - 1;
        }

        data[i].thread_id = i;
        data[i].start_port = start_port;
        data[i].end_port = end_port;

        pthread_create(&threads[i], NULL, port_scanner_thread, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}