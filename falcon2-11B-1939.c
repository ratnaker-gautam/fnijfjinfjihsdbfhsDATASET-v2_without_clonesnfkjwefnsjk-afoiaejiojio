//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        exit(1);
    }

    char* url = argv[1];
    char command[256];
    char response[1024];

    sprintf(command, "curl -s %s 2>/dev/null | awk '/Speed:/ {print $NF}'", url);

    int status = system(command);
    if (status!= 0) {
        fprintf(stderr, "Failed to execute command: %s\n", command);
        exit(1);
    }

    FILE* file = popen(command, "r");
    if (!file) {
        fprintf(stderr, "Failed to execute command: %s\n", command);
        exit(1);
    }

    fgets(response, sizeof(response), file);
    pclose(file);

    printf("Download Speed: %s\n", response);

    // Upload Speed
    sprintf(command, "curl -s %s 2>/dev/null | awk '/Speed:/ {print $NF}'", url);

    status = system(command);
    if (status!= 0) {
        fprintf(stderr, "Failed to execute command: %s\n", command);
        exit(1);
    }

    file = popen(command, "r");
    if (!file) {
        fprintf(stderr, "Failed to execute command: %s\n", command);
        exit(1);
    }

    fgets(response, sizeof(response), file);
    pclose(file);

    printf("Upload Speed: %s\n", response);

    return 0;
}