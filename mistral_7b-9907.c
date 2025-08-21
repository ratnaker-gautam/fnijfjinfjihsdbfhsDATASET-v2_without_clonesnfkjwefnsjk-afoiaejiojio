//MISTRAL-7B DATASET v1.0 Category: Intrusion detection system ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <math.h>

#define BUF_SIZE 1024
#define NUM_PACKETS 1000
#define PORT 8080

typedef struct {
    u_int8_t src[4];
    u_int8_t dst[4];
    u_int16_t len;
} packet_t;

double mean(double *data, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) sum += data[i];
    return sum / size;
}

double variance(double *data, int size) {
    double mean_val = mean(data, size);
    double sum_diff = 0;
    for (int i = 0; i < size; i++) sum_diff += pow(data[i] - mean_val, 2);
    return sum_diff / (size - 1);
}

void process_packet(packet_t *pkt) {
    static packet_t packets[NUM_PACKETS];
    static int idx = 0;

    if (idx < NUM_PACKETS) {
        packets[idx++] = *pkt;

        if (idx % 100 == 0) {
            double current_mean = mean(packets, idx);
            double current_var = variance(packets, idx);
            double std_dev = sqrt(current_var);

            if (pkt->len > current_mean + 3 * std_dev || pkt->len < current_mean - 3 * std_dev) {
                printf("Anomaly detected: Packet size %d deviates significantly from statistical mean (%f)\n", pkt->len, current_mean);
            }
        }
    }
}

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    while (1) {
        portno = ntohs(PORT);
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &clilen);

        packet_t pkt;
        recv(newsockfd, &pkt, sizeof(pkt), 0);

        process_packet(&pkt);

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}