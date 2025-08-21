//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_ADDR_LEN 128
#define MAX_HOSTNAME_LEN 256

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in serv_addr;
    char *ip_addr;
    char hostname[MAX_HOSTNAME_LEN];
    char ip_str[INET_ADDRSTRLEN];
    int ret;

    if (argc != 2) {
        printf("Usage: %s <ip_addr>\n", argv[0]);
        return 1;
    }

    ip_addr = argv[1];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    inet_pton(AF_INET, ip_addr, &serv_addr.sin_addr);

    ret = connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret < 0) {
        perror("connect");
        return 1;
    }

    ret = gethostname(hostname, MAX_HOSTNAME_LEN);
    if (ret < 0) {
        perror("gethostname");
        return 1;
    }

    inet_ntop(AF_INET, &serv_addr.sin_addr, ip_str, INET_ADDRSTRLEN);

    printf("Connected to %s (%s) on port 80\n", hostname, ip_str);

    close(sock);

    return 0;
}