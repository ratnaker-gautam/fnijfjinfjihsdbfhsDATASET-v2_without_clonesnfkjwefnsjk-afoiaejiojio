//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0
#define TIMEOUT_MS 2000

struct icmp_echo {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t id;
    uint16_t sequence;
    char data[1024];
};

static uint16_t calc_checksum(uint8_t *data, int len) {
    uint32_t sum = 0;
    for (int i = 0; i < len; i += 2) {
        sum += (data[i] << 8) | data[i + 1];
    }
    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }
    return ~sum;
}

static void print_usage(char *prog) {
    printf("Usage: %s <destination_ip>\n", prog);
}

static int send_ping(int sock, struct sockaddr_in *dst, char *data, int len) {
    struct icmp_echo request;
    struct timeval start, end;

    memset(&request, 0, sizeof(request));
    request.type = ICMP_ECHO_REQUEST;
    request.code = 0;
    request.id = getpid();
    request.checksum = calc_checksum((uint8_t *)&request, sizeof(request));

    memcpy(request.data, data, len);

    gettimeofday(&start, NULL);
    if (sendto(sock, &request, sizeof(request), 0, (struct sockaddr *) dst, sizeof(*dst)) < 0) {
        perror("sendto");
        return -1;
    }

    fd_set readset;
    FD_ZERO(&readset);
    FD_SET(sock, &readset);

    struct timeval timeout = {0, TIMEOUT_MS * 1000};
    int result = select(sock + 1, &readset, NULL, NULL, &timeout);
    if (result < 0) {
        perror("select");
        return -1;
    } else if (result == 0) {
        printf("Timeout\n");
        return -1;
    }

    struct sockaddr_in src;
    socklen_t addrlen = sizeof(src);
    struct icmp_echo reply;

    if (recvfrom(sock, &reply, sizeof(reply), 0, (struct sockaddr *) &src, &addrlen) < 0) {
        perror("recvfrom");
        return -1;
    }

    if (reply.id != request.id) {
        printf("Invalid ID\n");
        return -1;
    }

    gettimeofday(&end, NULL);
    long long elapsed = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;
    printf("%s: %lld ms\n", inet_ntoa(src.sin_addr), elapsed);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    struct sockaddr_in dst;
    memset(&dst, 0, sizeof(dst));
    dst.sin_family = AF_INET;
    if (inet_pton(AF_INET, argv[1], &dst.sin_addr) != 1) {
        printf("Invalid IP address\n");
        return EXIT_FAILURE;
    }

    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    int setting = 1;
    if (setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &setting, sizeof(setting)) < 0) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    char data[] = "Hello, world!";
    int len = strlen(data);

    for (int i = 0; i < 10; i++) {
        send_ping(sock, &dst, data, len);
        sleep(1);
    }

    close(sock);
    return EXIT_SUCCESS;
}