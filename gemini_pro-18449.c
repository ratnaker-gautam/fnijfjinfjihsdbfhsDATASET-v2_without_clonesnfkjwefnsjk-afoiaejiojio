//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <string.h>
#include <sys/time.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/*
 * Linus Torvalds style: don't use braces, don't indent, use tabs, one statement per line.
 */

#define min(a, b) (a < b ? a : b)
#define max(a, b) (a > b ? a : b)

struct timeval start;
struct timeval end;
long long total_bytes;
int sockfd;

static void usage(const char *progname)
{
	fprintf(stderr, "Usage: %s [-h] [-s server] [-p port] [-n nsecs]\n", progname);
	fprintf(stderr, "Test internet speed to a given server.\n");
	fprintf(stderr, "  -h    This help message\n");
	fprintf(stderr, "  -s    Server to connect to (default: google.com)\n");
	fprintf(stderr, "  -p    Port to connect to (default: 80)\n");
	fprintf(stderr, "  -n    Number of seconds to test (default: 10)\n");
}

static int connect_to_server(const char *server, int port)
{
	struct sockaddr_in servaddr;
	struct hostent *host;

	host = gethostbyname(server);
	if (host == NULL) {
		fprintf(stderr, "Error: gethostbyname(%s) failed\n", server);
		return -1;
	}

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1) {
		perror("Error: socket() failed");
		return -1;
	}

	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(port);
	servaddr.sin_addr = *((struct in_addr *) host->h_addr);
	memset(&servaddr.sin_zero, 0, sizeof(servaddr.sin_zero));

	if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
		perror("Error: connect() failed");
		return -1;
	}

	return 0;
}

static void download_data(int nsecs)
{
	char buf[1024];
	int nbytes;
	int total_bytes = 0;
	struct timeval start, end;

	gettimeofday(&start, NULL);

	while (total_bytes < nsecs * 1024) {
		nbytes = read(sockfd, buf, sizeof(buf));
		if (nbytes == -1) {
			perror("Error: read() failed");
			break;
		}
		total_bytes += nbytes;
	}

	gettimeofday(&end, NULL);

	total_bytes = end.tv_sec - start.tv_sec;
	total_bytes = total_bytes * 1000000 + end.tv_usec - start.tv_usec;
}

static void print_results(int nsecs)
{
	printf("Download speed: %.2f Mbps\n", (float) total_bytes / nsecs / 1024 / 1024 * 8);
}

int main(int argc, char **argv)
{
	char *server = "google.com";
	int port = 80;
	int nsecs = 10;
	int c;

	while ((c = getopt(argc, argv, "hs:p:n:")) != -1) {
		switch (c) {
		case 'h':
			usage(argv[0]);
			return 0;
		case 's':
			server = optarg;
			break;
		case 'p':
			port = atoi(optarg);
			break;
		case 'n':
			nsecs = atoi(optarg);
			break;
		default:
			usage(argv[0]);
			return 1;
		}
	}

	if (connect_to_server(server, port) == -1) {
		return 1;
	}

	download_data(nsecs);
	print_results(nsecs);

	close(sockfd);
	return 0;
}