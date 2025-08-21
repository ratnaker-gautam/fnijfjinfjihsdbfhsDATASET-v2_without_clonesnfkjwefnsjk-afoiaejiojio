//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <stdarg.h>

#define BUF_SIZE 65536

void print_usage() {
	printf("Usage: %s <interface>\n", __FILE__);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
	int sock, err;
	struct sockaddr_ll addr;
	unsigned char buf[BUF_SIZE];
	int num_bytes;

	if (argc != 2) {
		print_usage();
	}

	sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
	if (sock < 0) {
		perror("socket");
		exit(EXIT_FAILURE);
	}

	memset(&addr, 0, sizeof(addr));
	addr.sll_family = AF_PACKET;
	addr.sll_protocol = htons(ETH_P_ALL);
	addr.sll_ifindex = if_nametoindex(argv[1]);
	if (addr.sll_ifindex == 0) {
		perror("if_nametoindex");
		exit(EXIT_FAILURE);
	}

	err = bind(sock, (struct sockaddr *) &addr, sizeof(addr));
	if (err < 0) {
		perror("bind");
		exit(EXIT_FAILURE);
	}

	while (1) {
		num_bytes = recvfrom(sock, buf, BUF_SIZE, 0, NULL, NULL);
		if (num_bytes < 0) {
			perror("recvfrom");
			exit(EXIT_FAILURE);
		}

		printf("Received %d bytes from %s\n", num_bytes, argv[1]);
		printf("Packet contents:\n");

		for (int i = 0; i < num_bytes; i++) {
			printf("%02x ", buf[i]);
		}

		printf("\n\n");
	}

	close(sock);
	return EXIT_SUCCESS;
}