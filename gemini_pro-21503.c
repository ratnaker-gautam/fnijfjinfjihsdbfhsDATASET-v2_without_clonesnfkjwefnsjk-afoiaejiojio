//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: standalone
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define CHKSUM_LEN 4

typedef uint32_t chksum_t;

static void print_usage(void)
{
	fprintf(stderr, "Usage: chksum <file>\n");
}

static chksum_t calc_chksum(const char *fname)
{
	FILE *fp;
	uint8_t buf[1024];
	chksum_t chksum = 0;
	size_t len;

	fp = fopen(fname, "rb");
	if (!fp) {
		perror("fopen");
		return 0;
	}

	while ((len = fread(buf, 1, sizeof(buf), fp)) != 0) {
		for (size_t i = 0; i < len; i++) {
			chksum += buf[i];
		}
	}

	fclose(fp);

	return chksum;
}

static void print_chksum(chksum_t chksum)
{
	printf("%08x\n", chksum);
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		print_usage();
		return EXIT_FAILURE;
	}

	chksum_t chksum = calc_chksum(argv[1]);

	print_chksum(chksum);

	return EXIT_SUCCESS;
}