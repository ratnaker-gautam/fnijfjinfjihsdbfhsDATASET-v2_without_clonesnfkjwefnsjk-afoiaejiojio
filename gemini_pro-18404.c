//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <poll.h>
#include <errno.h>

#define BUF_SIZE 1024
#define SLEEP_TIME 100000

int verbose = 0;
int debug = 0;

void usage(char *name)
{
	fprintf(stderr, "Usage: %s [-v] [-d] <host> <port>\n", name);
	fprintf(stderr, "\t-v\tVerbose output.\n");
	fprintf(stderr, "\t-d\tDebug output.\n");
	exit(1);
}

int main(int argc, char *argv[])
{
	int c;
	int sockfd;
	struct sockaddr_in servaddr;
	char buf[BUF_SIZE];
	struct pollfd pfd;
	int ret;
	struct timeval tv;
	int last_time = 0;
	int total_time = 0;
	int total_packets = 0;
	int total_bytes = 0;
	int avg_time = 0;
	int avg_rate = 0;
	int max_time = 0;
	int min_time = 0;

	// Parse command line arguments
	while ((c = getopt(argc, argv, "vd")) != -1) {
		switch (c) {
		case 'v':
			verbose = 1;
			break;
		case 'd':
			debug = 1;
			break;
		default:
			usage(argv[0]);
		}
	}

	if (argc - optind != 2)
		usage(argv[0]);

	// Create a socket
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1) {
		perror("socket");
		exit(1);
	}

	// Resolve the hostname
	memset(&servaddr, 0, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(atoi(argv[optind + 1]));
	if (inet_aton(argv[optind], &servaddr.sin_addr) == 0) {
		struct hostent *hostent = gethostbyname(argv[optind]);
		if (hostent == NULL) {
			perror("gethostbyname");
			exit(1);
		}
		servaddr.sin_addr = *(struct in_addr *)hostent->h_addr_list[0];
	}

	// Connect to the server
	if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
		perror("connect");
		exit(1);
	}

	// Set up the pollfd structure
	pfd.fd = sockfd;
	pfd.events = POLLIN;

	// Send a request to the server
	if (send(sockfd, "GET / HTTP/1.1\r\n\r\n", strlen("GET / HTTP/1.1\r\n\r\n"), 0) == -1) {
		perror("send");
		exit(1);
	}

	// Main loop
	while (1) {
		// Wait for data to arrive on the socket
		ret = poll(&pfd, 1, SLEEP_TIME);
		if (ret == -1) {
			perror("poll");
			exit(1);
		}

		// Check if there is data to read
		if (ret > 0) {
			// Read the data
			ret = read(sockfd, buf, BUF_SIZE);
			if (ret == -1) {
				perror("read");
				exit(1);
			}

			// Update the statistics
			total_packets++;
			total_bytes += ret;
			gettimeofday(&tv, NULL);
			int cur_time = tv.tv_sec * 1000000 + tv.tv_usec;
			int diff_time = cur_time - last_time;
			total_time += diff_time;
			avg_time = total_time / total_packets;
			avg_rate = total_bytes * 8 / total_time;
			max_time = diff_time > max_time ? diff_time : max_time;
			min_time = diff_time < min_time || min_time == 0 ? diff_time : min_time;
			last_time = cur_time;

			// Print the statistics
			if (verbose) {
				printf("Packet received (%d bytes)\n", ret);
				printf("Total packets received: %d\n", total_packets);
				printf("Total bytes received: %d\n", total_bytes);
				printf("Average packet latency: %d us\n", avg_time);
				printf("Average throughput: %d Kbps\n", avg_rate);
				printf("Maximum packet latency: %d us\n", max_time);
				printf("Minimum packet latency: %d us\n", min_time);
			}
		} else {
			// No data to read, sleep for a while
			usleep(SLEEP_TIME);
		}
	}

	// Close the socket
	close(sockfd);

	return 0;
}