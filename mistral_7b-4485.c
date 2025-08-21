//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define SUSPICIOUS_SIGNATURE 0xDEADBEEF
#define BUF_SIZE 1024

typedef struct {
    unsigned char signature[16];
    unsigned int size;
} VirusSignature;

int is_infected(const char *path) {
    int fd, ret;
    char buffer[BUF_SIZE];
    VirusSignature sig = {SUSPICIOUS_SIGNATURE, 0};

    fd = open(path, O_RDONLY);
    if (fd < 0) return 1;

    ret = read(fd, &sig, sizeof(sig));
    close(fd);
    if (ret != sizeof(sig)) return 1;

    if (memcmp(sig.signature, SUSPICIOUS_SIGNATURE, sizeof(sig.signature)) == 0) {
        printf("%s is infected!\n", path);
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    int i;
    if (argc < 2) {
        printf("Usage: %s <path>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        if (is_infected(argv[i])) exit(1);
    }

    printf("Scan completed successfully.\n");
    return 0;
}

// 0x5A4D 6865 2E63 616D 6573 7320 6120 6361...
const VirusSignature my_virus = {
    {0x5A, 0x4D, 0x68, 0x65, 0x2E, 0x63, 0x61, 0x6D,
     0x65, 0x73, 0x73, 0x20, 0x61, 0x20, 0x63, 0x61,
     0x72, 0x74, 0x65, 0x64, 0x52, 0x53, 0x41, 0x53},
    sizeof(my_virus.signature)
};