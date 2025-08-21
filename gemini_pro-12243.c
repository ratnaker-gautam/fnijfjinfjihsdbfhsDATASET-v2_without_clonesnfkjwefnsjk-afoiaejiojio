//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct conversion_request {
	char from_unit;
	char to_unit;
	double value;
};

struct conversion_response {
	double converted_value;
};

int main() {
	int server_fd, client_fd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_addr_len;
	char buffer[1024];

	// Create the server socket
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1) {
		perror("socket");
		exit(EXIT_FAILURE);
	}

	// Set up the server address
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(PORT);

	// Bind the server socket to the address
	if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
		perror("bind");
		exit(EXIT_FAILURE);
	}

	// Listen for incoming connections
	if (listen(server_fd, 5) == -1) {
		perror("listen");
		exit(EXIT_FAILURE);
	}

	while (1) {
		// Accept incoming connections
		client_addr_len = sizeof(client_addr);
		client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
		if (client_fd == -1) {
			perror("accept");
			continue;
		}

		// Read the conversion request from the client
		struct conversion_request request;
		if (read(client_fd, &request, sizeof(request)) == -1) {
			perror("read");
			close(client_fd);
			continue;
		}

		// Convert the value
		double converted_value;
		switch (request.from_unit) {
			case 'm':
				if (request.to_unit == 'cm') {
					converted_value = request.value * 100;
				} else if (request.to_unit == 'in') {
					converted_value = request.value * 39.3701;
				} else {
					converted_value = request.value;
				}
				break;
			case 'cm':
				if (request.to_unit == 'm') {
					converted_value = request.value / 100;
				} else if (request.to_unit == 'in') {
					converted_value = request.value * 0.393701;
				} else {
					converted_value = request.value;
				}
				break;
			case 'in':
				if (request.to_unit == 'm') {
					converted_value = request.value / 39.3701;
				} else if (request.to_unit == 'cm') {
					converted_value = request.value * 2.54;
				} else {
					converted_value = request.value;
				}
				break;
			default:
				converted_value = request.value;
				break;
		}

		// Send the conversion response to the client
		struct conversion_response response;
		response.converted_value = converted_value;
		if (write(client_fd, &response, sizeof(response)) == -1) {
			perror("write");
			close(client_fd);
			continue;
		}

		// Close the client connection
		close(client_fd);
	}

	// Close the server socket
	close(server_fd);

	return 0;
}