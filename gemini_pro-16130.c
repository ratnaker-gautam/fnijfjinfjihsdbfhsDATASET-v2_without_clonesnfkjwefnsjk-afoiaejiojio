//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define BUFF_SIZE 1024

struct timeval start, end;

double get_time() {
    struct timeval now;
    gettimeofday(&now, NULL);
    return (now.tv_sec - start.tv_sec) + (now.tv_usec - start.tv_usec) / 1000000.0;
}

int main() {
    char *url = "https://raw.githubusercontent.com/espressif/esp-idf/master/components/nvs_flash/include/nvs.h";
    FILE *fp = fopen(url, "rb");
    if (!fp) {
        printf("Failed to open URL: %s\n", url);
        return EXIT_FAILURE;
    }

    // Get the initial time
    gettimeofday(&start, NULL);

    // Buffer to store the downloaded data
    char buff[BUFF_SIZE];
    int bytes_read;

    // Download the file and measure the time taken
    while ((bytes_read = fread(buff, 1, BUFF_SIZE, fp)) > 0) {
        // Do nothing with the downloaded data
    }

    // Close the file
    fclose(fp);

    // Get the current time
    gettimeofday(&end, NULL);

    // Calculate the download time
    double time_taken = get_time();

    // Calculate the download speed
    double speed = (double)BUFF_SIZE * bytes_read / time_taken / 1024.0 / 1024.0;

    // Print the results
    printf("Download speed: %.2f MB/s\n", speed);

    return EXIT_SUCCESS;
}