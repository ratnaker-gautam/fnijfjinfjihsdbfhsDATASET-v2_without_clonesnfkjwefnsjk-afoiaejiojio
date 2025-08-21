//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void init_ports(struct port_info *ports, int num_ports) {
    int i;
    for (i = 0; i < num_ports; i++) {
        ports[i].port = i + 1;
        ports[i].host = malloc(32);
        snprintf(ports[i].host, 32, "localhost:%d", ports[i].port);
    }
}

void print_ports(struct port_info *ports, int num_ports) {
    int i;
    for (i = 0; i < num_ports; i++) {
        printf("%d - %s\n", ports[i].port, ports[i].host);
    }
}

int main(void) {
    struct port_info ports[PORT_RANGE];
    int num_ports = PORT_RANGE;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    int ret;

    init_ports(ports, num_ports);

    for (int i = 0; i < num_ports; i++) {
        ret = connect(sock, (struct sockaddr *)&ports[i], sizeof(ports[i]));
        if (ret < 0) {
            perror("connect failed");
            exit(1);
        }
        printf("Connected to %s\n", ports[i].host);
    }

    print_ports(ports, num_ports);

    for (int i = 0; i < num_ports; i++) {
        close(sock);
    }

    return 0;
}