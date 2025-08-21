//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BUFSIZE 1024

uint32_t crc32(const uint8_t *buf, size_t len)
{
	uint32_t crc = 0xFFFFFFFF;
	for (size_t i = 0; i < len; i++) {
		crc ^= buf[i];
		for (size_t j = 0; j < 8; j++) {
			if (crc & 1) {
				crc = (crc >> 1) ^ 0xEDB88320;
			} else {
				crc >>= 1;
			}
		}
	}
	return ~crc;
}

int main(int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		return EXIT_FAILURE;
	}

	FILE *fp = fopen(argv[1], "rb");
	if (fp == NULL) {
		perror("fopen");
		return EXIT_FAILURE;
	}

	uint8_t buf[BUFSIZE];
	size_t nread;
	uint32_t crc = 0xFFFFFFFF;
	while ((nread = fread(buf, 1, BUFSIZE, fp)) > 0) {
		crc ^= crc32(buf, nread);
	}
	if (ferror(fp)) {
		perror("fread");
		fclose(fp);
		return EXIT_FAILURE;
	}
	fclose(fp);

	printf("%08x\n", ~crc);
	return EXIT_SUCCESS;
}