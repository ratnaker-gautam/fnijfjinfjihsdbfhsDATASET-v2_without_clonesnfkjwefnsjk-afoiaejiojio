//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pcap.h>

#define SNAPLEN 65535
#define PROMISC 1

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
	printf("Packet received\n");
}

int main() {
	pcap_t *handle;
	char errbuf[PCAP_ERRBUF_SIZE];
	char device[100] = "eth0";
	struct bpf_program filter;
	int res;

	handle = pcap_open_live(device, SNAPLEN, PROMISC, 0, errbuf);
	if (handle == NULL) {
		printf("Error: %s\n", errbuf);
		exit(1);
	}
	printf("Device opened\n");

	res = pcap_compile(handle, &filter, "tcp", 1, 0);
	if (res == -1) {
		printf("Error: %s\n", pcap_geterr(handle));
		exit(1);
	}
	printf("Filter compiled\n");

	res = pcap_setfilter(handle, &filter);
	if (res == -1) {
		printf("Error: %s\n", pcap_geterr(handle));
		exit(1);
	}
	printf("Filter set\n");

	pcap_loop(handle, -1, packet_handler, NULL);

	pcap_freecode(&filter);
	pcap_close(handle);
	printf("Program closed\n");

	return 0;
}