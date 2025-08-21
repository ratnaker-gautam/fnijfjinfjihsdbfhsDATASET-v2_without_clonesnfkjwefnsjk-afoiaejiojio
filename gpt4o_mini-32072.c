//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 2048

// Function to execute a shell command and capture its output
void execute_command(const char* command, char* output, size_t size) {
    FILE* fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command: %s\n", command);
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time - output it.
    if (fgets(output, size, fp) != NULL) {
        // Trim any new line character from the output
        output[strcspn(output, "\n")] = 0;
    }

    // Close the command stream
    pclose(fp);
}

// Function to conduct the speed test
void speed_test() {
    char download_output[BUFFER_SIZE];
    char upload_output[BUFFER_SIZE];

    printf("Starting internet speed test...\n");

    // Measure download speed
    const char* download_command = "curl -s -o /dev/null -w '%{speed_download}' https://speed.hetzner.de/100MB.bin";
    execute_command(download_command, download_output, BUFFER_SIZE);
    double download_speed = atof(download_output) / 1024.0;  // Convert from bytes per second to KB/s

    // Measure upload speed
    const char* upload_command = "curl -s -o /dev/null -w '%{speed_upload}' --data-binary @/dev/zero https://httpbin.org/post";
    execute_command(upload_command, upload_output, BUFFER_SIZE);
    double upload_speed = atof(upload_output) / 1024.0;  // Convert from bytes per second to KB/s

    // Display results
    printf("Download Speed: %.2f KB/s\n", download_speed);
    printf("Upload Speed: %.2f KB/s\n", upload_speed);

    printf("Internet speed test completed successfully.\n");
}

int main(int argc, char* argv[]) {
    // Start the speed test
    speed_test();

    return EXIT_SUCCESS;
}