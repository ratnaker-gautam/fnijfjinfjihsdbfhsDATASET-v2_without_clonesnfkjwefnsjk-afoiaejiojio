//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18
#define MAX_CHANNEL_NUM 14
#define MAX_SIGNAL_STR_LEN 9
#define MAX_SECURITY_STR_LEN 15

typedef struct {
    int sock;
    struct sockaddr_in server_addr;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char buffer[2048];
    int len;

    while ((len = recv(data->sock, buffer, sizeof(buffer), 0)) > 0) {
        buffer[len] = '\0';
        printf("%s\n", buffer);
    }

    close(data->sock);
    free(data);
    return NULL;
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    printf("Connected to server\n");

    pthread_t threads[MAX_THREADS];
    int thread_count = 0;

    while (1) {
        char input[1024];
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "scan") == 0) {
            send(server_sock, input, strlen(input), 0);
        } else if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    close(server_sock);
    return 0;
}