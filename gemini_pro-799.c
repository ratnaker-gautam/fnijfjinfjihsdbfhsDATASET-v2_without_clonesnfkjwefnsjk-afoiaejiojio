//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: invasive
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netdb.h>

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
	// Check for arguments
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
		return EXIT_FAILURE;
	}

	// Open the device for capturing
	pcap_t *handle = pcap_open_live(argv[1], BUFSIZ, 1, 1000, NULL);
	if (handle == NULL) {
		fprintf(stderr, "pcap_open_live: %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}

	// Set the filter
	struct bpf_program filter;
	if (pcap_compile(handle, &filter, "tcp", 1, 0) == -1) {
		fprintf(stderr, "pcap_compile: %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}
	if (pcap_setfilter(handle, &filter) == -1) {
		fprintf(stderr, "pcap_setfilter: %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}

	// Capture packets
	pcap_loop(handle, -1, got_packet, NULL);

	// Close the device
	pcap_close(handle);

	return EXIT_SUCCESS;
}

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
	// Get the IP header
	const struct ip *ip_header = (const struct ip *)(packet + sizeof(struct ether_header));

	// Get the TCP header
	const struct tcphdr *tcp_header = (const struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));

	// Get the source and destination addresses
	struct sockaddr_in source_address, destination_address;
	memset(&source_address, 0, sizeof(source_address));
	memset(&destination_address, 0, sizeof(destination_address));
	source_address.sin_family = AF_INET;
	source_address.sin_addr.s_addr = ip_header->ip_src.s_addr;
	destination_address.sin_family = AF_INET;
	destination_address.sin_addr.s_addr = ip_header->ip_dst.s_addr;

	// Print the packet information
	printf("Received packet from %s:%d to %s:%d\n", inet_ntoa(source_address.sin_addr), ntohs(tcp_header->th_sport),
	       inet_ntoa(destination_address.sin_addr), ntohs(tcp_header->th_dport));
}