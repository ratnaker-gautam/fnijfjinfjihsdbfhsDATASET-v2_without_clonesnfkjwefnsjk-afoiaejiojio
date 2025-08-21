//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/io.h>

#define PAGE_SIZE 4096

struct virus_signature {
	char *name;
	uint32_t size;
	uint8_t *signature;
};

struct virus_scanner {
	struct virus_signature *signatures;
	int num_signatures;
};

struct virus_scanner *virus_scanner_new(char *filename) {
	struct virus_scanner *scanner;
	FILE *file;
	char line[256];
	int i, j;

	scanner = malloc(sizeof(struct virus_scanner));
	if (!scanner) {
		perror("malloc");
		return NULL;
	}

	file = fopen(filename, "r");
	if (!file) {
		perror("fopen");
		free(scanner);
		return NULL;
	}

	i = 0;
	while (fgets(line, sizeof(line), file)) {
		if (line[0] == '#') {
			continue;
		}
		i++;
	}
	rewind(file);

	scanner->signatures = malloc(sizeof(struct virus_signature) * i);
	if (!scanner->signatures) {
		perror("malloc");
		fclose(file);
		free(scanner);
		return NULL;
	}

	scanner->num_signatures = 0;
	while (fgets(line, sizeof(line), file)) {
		if (line[0] == '#') {
			continue;
		}
		scanner->signatures[scanner->num_signatures].name = strdup(strtok(line, ","));
		scanner->signatures[scanner->num_signatures].size = strtol(strtok(NULL, ","), NULL, 10);
		scanner->signatures[scanner->num_signatures].signature = malloc(scanner->signatures[scanner->num_signatures].size);
		if (!scanner->signatures[scanner->num_signatures].signature) {
			perror("malloc");
			for (j = 0; j < scanner->num_signatures; j++) {
				free(scanner->signatures[j].name);
				free(scanner->signatures[j].signature);
			}
			free(scanner->signatures);
			fclose(file);
			free(scanner);
			return NULL;
		}
		for (j = 0; j < scanner->signatures[scanner->num_signatures].size; j++) {
			scanner->signatures[scanner->num_signatures].signature[j] = strtol(strtok(NULL, ","), NULL, 16);
		}
		scanner->num_signatures++;
	}

	fclose(file);
	return scanner;
}

void virus_scanner_free(struct virus_scanner *scanner) {
	int i;

	for (i = 0; i < scanner->num_signatures; i++) {
		free(scanner->signatures[i].name);
		free(scanner->signatures[i].signature);
	}
	free(scanner->signatures);
	free(scanner);
}

int virus_scanner_scan(struct virus_scanner *scanner, char *filename) {
	int fd, i, j;
	uint8_t *buffer;
	off_t filesize;
	int found = 0;

	fd = open(filename, O_RDONLY);
	if (fd == -1) {
		perror("open");
		return -1;
	}

	filesize = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);

	buffer = mmap(NULL, filesize, PROT_READ, MAP_PRIVATE, fd, 0);
	if (buffer == MAP_FAILED) {
		perror("mmap");
		close(fd);
		return -1;
	}

	for (i = 0; i < scanner->num_signatures; i++) {
		for (j = 0; j < filesize - scanner->signatures[i].size; j++) {
			if (!memcmp(&buffer[j], scanner->signatures[i].signature, scanner->signatures[i].size)) {
				found = 1;
				printf("Found virus %s at offset 0x%x\n", scanner->signatures[i].name, j);
			}
		}
	}

	munmap(buffer, filesize);
	close(fd);

	return found;
}

int main(int argc, char **argv) {
	struct virus_scanner *scanner;

	if (argc != 3) {
		printf("Usage: %s <signature file> <file to scan>\n", argv[0]);
		return 1;
	}

	scanner = virus_scanner_new(argv[1]);
	if (!scanner) {
		return 1;
	}

	if (virus_scanner_scan(scanner, argv[2])) {
		printf("File %s is infected\n", argv[2]);
	} else {
		printf("File %s is clean\n", argv[2]);
	}

	virus_scanner_free(scanner);
	return 0;
}