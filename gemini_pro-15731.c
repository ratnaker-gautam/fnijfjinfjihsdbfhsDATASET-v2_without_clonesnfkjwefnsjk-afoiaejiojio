//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

// Ethernet header
struct eth_header {
	u_char dst_mac[6];     // destination MAC address
	u_char src_mac[6];     // source MAC address
	u_short type;         // packet type (e.g. IP, ARP)
};

// IP header
struct ip_header {
	u_char version;          // version of the IP protocol (e.g. 4)
	u_char header_length;     // length of the IP header (in bytes)
	u_char type_of_service;    // type of service (e.g. best effort)
	u_short total_length;     // total length of the IP packet (in bytes)
	u_short identification;   // identification number of the IP packet
	u_short flags;           // flags (e.g. fragmentation)
	u_char time_to_live;      // time-to-live of the IP packet
	u_char protocol;          // protocol (e.g. TCP, UDP)
	u_short checksum;        // checksum of the IP header
	u_char source_ip[4];      // source IP address
	u_char destination_ip[4]; // destination IP address
};

// TCP header
struct tcp_header {
	u_short source_port;      // source port number
	u_short destination_port; // destination port number
	u_int sequence_number;   // sequence number
	u_int acknowledgement_number; // acknowledgement number
	u_char header_length;     // length of the TCP header (in bytes)
	u_char flags;           // flags (e.g. SYN, ACK, FIN)
	u_short window;          // window size
	u_short checksum;        // checksum of the TCP header
	u_short urgent_pointer;   // urgent pointer
};

// UDP header
struct udp_header {
	u_short source_port;      // source port number
	u_short destination_port; // destination port number
	u_short length;           // length of the UDP header and data (in bytes)
	u_short checksum;        // checksum of the UDP header and data
};

// Print the MAC address
void print_mac(u_char *mac) {
	printf("%02x:%02x:%02x:%02x:%02x:%02x\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

// Print the IP address
void print_ip(u_char *ip) {
	printf("%d.%d.%d.%d\n", ip[0], ip[1], ip[2], ip[3]);
}

// Print the TCP header
void print_tcp(struct tcp_header *tcp) {
	printf("Source port: %d\n", ntohs(tcp->source_port));
	printf("Destination port: %d\n", ntohs(tcp->destination_port));
	printf("Sequence number: %u\n", ntohl(tcp->sequence_number));
	printf("Acknowledgement number: %u\n", ntohl(tcp->acknowledgement_number));
	printf("Header length: %d bytes\n", tcp->header_length * 4);
	printf("Flags: %x\n", tcp->flags);
	printf("Window size: %d bytes\n", ntohs(tcp->window));
	printf("Checksum: %x\n", ntohs(tcp->checksum));
	printf("Urgent pointer: %d\n", ntohs(tcp->urgent_pointer));
}

// Print the UDP header
void print_udp(struct udp_header *udp) {
	printf("Source port: %d\n", ntohs(udp->source_port));
	printf("Destination port: %d\n", ntohs(udp->destination_port));
	printf("Length: %d bytes\n", ntohs(udp->length));
	printf("Checksum: %x\n", ntohs(udp->checksum));
}

// Packet capture callback
void packet_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
	// Get the Ethernet header
	struct eth_header *eth = (struct eth_header *)packet;

	// Print the Ethernet header
	printf("Ethernet header:\n");
	printf("Destination MAC: ");
	print_mac(eth->dst_mac);
	printf("Source MAC: ");
	print_mac(eth->src_mac);
	printf("Type: %x\n", ntohs(eth->type));

	// Get the IP header
	struct ip_header *ip = (struct ip_header *)(packet + sizeof(struct eth_header));

	// Print the IP header
	printf("IP header:\n");
	printf("Version: %d\n", ip->version);
	printf("Header length: %d bytes\n", ip->header_length * 4);
	printf("Type of service: %x\n", ip->type_of_service);
	printf("Total length: %d bytes\n", ntohs(ip->total_length));
	printf("Identification: %x\n", ntohs(ip->identification));
	printf("Flags: %x\n", ip->flags);
	printf("Time-to-live: %d\n", ip->time_to_live);
	printf("Protocol: %d\n", ip->protocol);
	printf("Checksum: %x\n", ntohs(ip->checksum));
	printf("Source IP: ");
	print_ip(ip->source_ip);
	printf("Destination IP: ");
	print_ip(ip->destination_ip);

	// Get the TCP or UDP header
	if (ip->protocol == 6) { // TCP
		struct tcp_header *tcp = (struct tcp_header *)(packet + sizeof(struct eth_header) + sizeof(struct ip_header));

		// Print the TCP header
		print_tcp(tcp);
	} else if (ip->protocol == 17) { // UDP
		struct udp_header *udp = (struct udp_header *)(packet + sizeof(struct eth_header) + sizeof(struct ip_header));

		// Print the UDP header
		print_udp(udp);
	}

	printf("\n");
}

int main(int argc, char *argv[]) {
	// Check the arguments
	if (argc != 2) {
		printf("Usage: %s <interface>\n", argv[0]);
		return -1;
	}

	// Get the interface
	char *interface = argv[1];

	// Open the device
	pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, NULL);
	if (handle == NULL) {
		printf("Error opening the device: %s\n", pcap_geterr(handle));
		return -1;
	}

	// Set the filter
	struct bpf_program filter;
	if (pcap_compile(handle, &filter, "port 80", 1, 0) == -1) {
		printf("Error compiling the filter: %s\n", pcap_geterr(handle));
		return -1;
	}
	if (pcap_setfilter(handle, &filter) == -1) {
		printf("Error setting the filter: %s\n", pcap_geterr(handle));
		return -1;
	}

	// Start the capture loop
	pcap_loop(handle, -1, packet_callback, NULL);

	// Close the device
	pcap_close(handle);

	return 0;
}