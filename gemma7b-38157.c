//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAX_HOSTS 255

typedef struct HostEntry {
    char host[255];
    int status;
    time_t last_ping;
} HostEntry;

HostEntry hosts[MAX_HOSTS];

void ping_host(char *host) {
    int sockfd, res, send_size, recv_size;
    struct sockaddr_in srv_addr;
    struct hostent *hp;

    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(8080);
    hp = gethostbyname(host);
    srv_addr.sin_addr.s_addr = hp->h_addr;

    sockfd = socket(AF_INET, SOCK_DGRAM, htons(IPPROTO_UDP));
    send_size = write(sockfd, "PING", 5);
    recv_size = read(sockfd, hosts[0].status, 1);

    if (recv_size > 0) {
        hosts[0].status = hosts[0].status - 1;
    } else {
        hosts[0].status = -1;
    }

    close(sockfd);
}

int main() {
    int i, j, num_hosts = 0;

    for (i = 0; i < MAX_HOSTS; i++) {
        hosts[i].status = -1;
    }

    printf("Enter the number of hosts to ping: ");
    scanf("%d", &num_hosts);

    for (i = 0; i < num_hosts; i++) {
        printf("Enter the host name: ");
        scanf("%s", hosts[i].host);
        ping_host(hosts[i].host);
    }

    printf("Host Status:\n");
    for (i = 0; i < num_hosts; i++) {
        printf("%s: %d\n", hosts[i].host, hosts[i].status);
    }

    return 0;
}