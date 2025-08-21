//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAX_PARTITIONS 4
#define MAX_FILENAME_LEN 255

typedef struct {
    char partition_name[MAX_FILENAME_LEN];
    off_t partition_offset;
    size_t partition_size;
} Partition;

typedef struct {
    Partition partitions[MAX_PARTITIONS];
    int partition_count;
} Disk;

void initialize_disk(Disk *disk) {
    disk->partition_count = 0;
}

void add_partition(Disk *disk, const char *name, off_t offset, size_t size) {
    if (disk->partition_count < MAX_PARTITIONS) {
        strncpy(disk->partitions[disk->partition_count].partition_name, name, MAX_FILENAME_LEN);
        disk->partitions[disk->partition_count].partition_offset = offset;
        disk->partitions[disk->partition_count].partition_size = size;
        disk->partition_count++;
    } else {
        printf("Maximum partitions reached.\n");
    }
}

void read_partition_data(int fd, const Partition *partition, const char *output_file) {
    char buffer[BLOCK_SIZE];
    ssize_t bytes_read;
    FILE *output_fp;

    output_fp = fopen(output_file, "w");
    if (!output_fp) {
        perror("Failed to open output file");
        return;
    }

    lseek(fd, partition->partition_offset, SEEK_SET);
    
    size_t total_bytes_read = 0;
    while (total_bytes_read < partition->partition_size) {
        bytes_read = read(fd, buffer, BLOCK_SIZE);
        if (bytes_read <= 0) {
            if (bytes_read < 0)
                perror("Read error");
            break;
        }
        fwrite(buffer, 1, bytes_read, output_fp);
        total_bytes_read += bytes_read;
    }
    
    fclose(output_fp);
}

void recover_data(const char *disk_image, const char *output_dir) {
    int fd = open(disk_image, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open disk image");
        return;
    }
    
    Disk disk;
    initialize_disk(&disk);
    
    // This simulates adding example partitions; in a real-case you'd read this from a partition table.
    add_partition(&disk, "Partition1", 1024 * BLOCK_SIZE, 5 * BLOCK_SIZE); // 5 KB
    add_partition(&disk, "Partition2", 2048 * BLOCK_SIZE, 3 * BLOCK_SIZE); // 3 KB

    for (int i = 0; i < disk.partition_count; i++) {
        char output_file[MAX_FILENAME_LEN];
        snprintf(output_file, sizeof(output_file), "%s/%s_recovered.bin", output_dir, disk.partitions[i].partition_name);
        printf("Recovering data from: %s to %s\n", disk.partitions[i].partition_name, output_file);
        read_partition_data(fd, &disk.partitions[i], output_file);
    }
    
    close(fd);
    printf("Data recovery completed.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <disk_image> <output_directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *disk_image = argv[1];
    const char *output_directory = argv[2];

    recover_data(disk_image, output_directory);
    
    return EXIT_SUCCESS;
}