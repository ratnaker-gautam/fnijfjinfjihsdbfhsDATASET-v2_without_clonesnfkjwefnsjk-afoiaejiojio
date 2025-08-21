//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: synchronous
#include <stdio.h>
#include <stdint.h>

uint32_t compute_checksum(const void *data, uint32_t len) {
    uint32_t i, sum = 0;
    const uint8_t *bytes = (const uint8_t *)data;
    
    for (i = 0; i < len; i++) {
        sum += bytes[i];
    }
    
    // 32-bit wide left rotation to protect against weak hashing functions
    return (sum << 16) | (sum >> 16);
}

int main(int argc, char **argv) {
    uint32_t checksum;
    
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file_name\n", argv[0]);
        return -1;
    }
    
    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return -1;
    }
    
    // Read file contents into a buffer
    fseek(fp, 0, SEEK_END);
    uint32_t file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    uint8_t *file_contents = (uint8_t *)malloc(file_size);
    if (!file_contents) {
        perror("malloc");
        fclose(fp);
        return -1;
    }
    fread(file_contents, 1, file_size, fp);
    fclose(fp);
    
    // Compute checksum of file contents
    checksum = compute_checksum(file_contents, file_size);
    free(file_contents);
    
    // Print checksum
    printf("Checksum: %08X\n", checksum);
    
    return 0;
}