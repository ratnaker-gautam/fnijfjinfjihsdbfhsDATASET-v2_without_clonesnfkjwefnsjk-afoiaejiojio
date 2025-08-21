//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define NUM_DISKS 10
#define SOURCE "source"
#define DESTINATION "destination"
#define AUXILIARY "auxiliary"

void hanoi(int num_disks, char from_rod, char to_rod, char aux_rod) {
    if (num_disks > 0) {
        hanoi(num_disks - 1, from_rod, aux_rod, to_rod);
        printf("Move disk %d from rod %c to rod %c\n", num_disks, from_rod, to_rod);
        fd_move_disk(num_disks, from_rod, to_rod);
        hanoi(num_disks - 1, aux_rod, to_rod, from_rod);
    }
}

void fd_move_disk(int disk_num, char from_rod, char to_rod) {
    char filename_source[20], filename_auxiliary[20], filename_destination[20];

    snprintf(filename_source, sizeof(filename_source), "%s/%d", SOURCE, disk_num);
    snprintf(filename_auxiliary, sizeof(filename_auxiliary), "%s/%d", AUXILIARY, disk_num);
    snprintf(filename_destination, sizeof(filename_destination), "%s/%d", DESTINATION, disk_num);

    int source_file = open(filename_source, O_RDONLY);
    int auxiliary_file = open(filename_auxiliary, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    int destination_file = open(filename_destination, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (source_file < 0 || auxiliary_file < 0 || destination_file < 0) {
        perror("Error opening files\n");
        exit(EXIT_FAILURE);
    }

    ssize_t bytes_read = read(source_file, NULL, 0);
    if (bytes_read > 0) {
        write(destination_file, "Disk", 4);
        write(destination_file, &disk_num, sizeof(int));
        bytes_read = read(source_file, NULL, 0);
    }

    close(source_file);
    close(auxiliary_file);
    close(destination_file);
}

int main() {
    printf("Hanoi Tower Problem Solver\n");
    hanoi(NUM_DISKS, 'A', 'C', 'B');
    return 0;
}