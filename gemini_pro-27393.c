//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <pthread.h>
#include <getopt.h>

#define BUFF_SIZE 1024
#define THREAD_COUNT 10

typedef struct {
    char *host;
    int port;
} target_t;

typedef struct {
    int sockfd;
    target_t target;
} thread_data_t;

void *scan_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int sockfd = data->sockfd;
    target_t target = data->target;

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(target.host);
    addr.sin_port = htons(target.port);

    int res = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));
    if (res == 0) {
        printf("[+] Port %d open on %s\n", target.port, target.host);
    } else if (errno == ECONNREFUSED) {
        printf("[-] Port %d closed on %s\n", target.port, target.host);
    } else {
        perror("Error connecting to socket");
    }

    close(sockfd);
    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    char *host = NULL;
    int port_start = 0;
    int port_end = 0;
    int c;

    while ((c = getopt(argc, argv, "h:p:")) != -1) {
        switch (c) {
            case 'h':
                host = optarg;
                break;
            case 'p':
                port_start = atoi(optarg);
                port_end = atoi(strchr(optarg, '-') + 1);
                break;
            default:
                printf("Usage: %s -h <host> -p <port range>\n", argv[0]);
                return EXIT_FAILURE;
        }
    }

    if (host == NULL || port_start == 0 || port_end == 0) {
        printf("Error: Missing required arguments\n");
        return EXIT_FAILURE;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    pthread_t threads[THREAD_COUNT];
    int num_threads = 0;

    for (int i = port_start; i <= port_end; i++) {
        target_t target = {host, i};

        thread_data_t *data = malloc(sizeof(thread_data_t));
        data->sockfd = sockfd;
        data->target = target;

        pthread_create(&threads[num_threads++], NULL, scan_thread, (void *) data);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}