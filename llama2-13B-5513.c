//LLAMA2-13B DATASET v1.0 Category: Data recovery tool ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <inttypes.h>

#define BUFFER_SIZE 1024

struct sector_info {
    uint32_t sector_number;
    uint32_t sector_size;
    uint8_t data[512];
};

int main(void) {
    // Sanity check
    if (sizeof(struct sector_info) != 512) {
        printf("Error: Struct sector_info size mismatch\n");
        return 1;
    }

    // Open the device file
    int fd = open("/dev/sda1", O_RDONLY);
    if (fd == -1) {
        printf("Error: Opening device file failed\n");
        return 2;
    }

    // Get the device size
    struct stat stat_buf;
    fstat(fd, &stat_buf);
    uint64_t device_size = stat_buf.st_size;

    // Calculate the number of sectors
    uint32_t sector_count = device_size / 512;

    // Allocate memory for the sector buffer
    struct sector_info *sector_buffer = calloc(sector_count, sizeof(struct sector_info));
    if (!sector_buffer) {
        printf("Error: Memory allocation failed\n");
        return 3;
    }

    // Read the device sector by sector
    for (uint32_t i = 0; i < sector_count; i++) {
        // Calculate the current sector number and size
        uint32_t curr_sector_number = i * 512 / 512;
        uint32_t curr_sector_size = min(512, device_size - (i * 512));

        // Read the sector data
        read(fd, sector_buffer[i].data, curr_sector_size);

        // Print the sector number and data
        printf("Sector %u:", curr_sector_number);
        for (uint8_t j = 0; j < curr_sector_size; j++) {
            printf(" %02x", sector_buffer[i].data[j]);
        }
        printf("\n");
    }

    // Free memory
    free(sector_buffer);

    // Close the device file
    close(fd);

    return 0;
}