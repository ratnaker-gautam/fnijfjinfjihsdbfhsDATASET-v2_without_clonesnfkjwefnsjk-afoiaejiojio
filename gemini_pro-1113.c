//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define DEFAULT_PORT 5555
#define DEFAULT_INTERVAL 1

struct timeval start_time;
long long total_bytes = 0;
int interval = DEFAULT_INTERVAL;
int port = DEFAULT_PORT;

void usage() {
    fprintf(stderr, "Usage: ./qos-monitor [options]\n\n");
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -p PORT  : Set the port to listen on (default: %d)\n", DEFAULT_PORT);
    fprintf(stderr, "  -i INTERVAL  : Set the interval between measurements (default: %d seconds)\n\n", DEFAULT_INTERVAL);
    exit(1);
}

int main(int argc, char **argv) {
    int opt;
    while ((opt = getopt(argc, argv, "p:i:")) != -1) {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                break;
            case 'i':
                interval = atoi(optarg);
                if (interval <= 0) {
                    fprintf(stderr, "Invalid interval value: %s\n", optarg);
                    usage();
                }
                break;
            default:
                usage();
        }
    }

    gettimeofday(&start_time, NULL);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    while (1) {
        char buf[MAX_DATA_SIZE];
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        int n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&client_addr, &client_addr_len);
        if (n < 0) {
            perror("recvfrom");
            continue;
        }

        total_bytes += n;

        struct timeval current_time;
        gettimeofday(&current_time, NULL);
        long long elapsed_time = (current_time.tv_sec - start_time.tv_sec) * 1000 + (current_time.tv_usec - start_time.tv_usec) / 1000;

        if (elapsed_time >= interval * 1000) {
            double throughput = total_bytes / elapsed_time * 8 / 1000;
            printf("Throughput: %.2f Mbps\n", throughput);

            total_bytes = 0;
            start_time = current_time;
        }
    }

    return 0;
}