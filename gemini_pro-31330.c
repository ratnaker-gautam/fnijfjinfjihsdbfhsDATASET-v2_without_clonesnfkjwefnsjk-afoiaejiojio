//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "This is a secret key"
#define KEYLEN strlen(KEY)

void encrypt(char *buf, int len)
{
    int i;
    for (i = 0; i < len; i++) {
        buf[i] ^= KEY[i % KEYLEN];
    }
}

void decrypt(char *buf, int len)
{
    int i;
    for (i = 0; i < len; i++) {
        buf[i] ^= KEY[i % KEYLEN];
    }
}

int main(int argc, char **argv)
{
    char buf[1024];
    int len;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    len = fread(buf, 1, sizeof(buf), fp);
    fclose(fp);

    encrypt(buf, len);

    fp = fopen(argv[1], "wb");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    fwrite(buf, 1, len, fp);
    fclose(fp);

    printf("File encrypted.\n");

    return 0;
}