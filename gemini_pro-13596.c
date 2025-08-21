//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Linus Torvalds
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>

#define MAX_PATH 1024

char *backup_dir;
char *file_list;

void usage(void) {
	printf("Usage: %s [-d <backup_dir>] [-f <file_list>]\n", "c_file_backup_system");
	printf("Options:\n");
	printf("  -d <backup_dir>: Specify the backup directory.\n");
	printf("  -f <file_list>: Specify a file containing a list of files to backup.\n");
	exit(1);
}

int main(int argc, char *argv[]) {
	int c;
	while ((c = getopt(argc, argv, "d:f:")) != -1) {
		switch (c) {
		case 'd':
			backup_dir = optarg;
			break;
		case 'f':
			file_list = optarg;
			break;
		default:
			usage();
		}
	}

	if (!backup_dir) {
		printf("Error: Missing backup directory.\n");
		usage();
	}

	if (!file_list) {
		printf("Error: Missing file list.\n");
		usage();
	}

	// Create the backup directory if it doesn't exist.
	if (mkdir(backup_dir, 0755) != 0) {
		printf("Error: Could not create backup directory.\n");
		exit(1);
	}

	// Open the file list.
	FILE *f = fopen(file_list, "r");
	if (!f) {
		printf("Error: Could not open file list.\n");
		exit(1);
	}

	// Read each file name from the file list.
	char *file_name;
	while ((file_name = fgets(NULL, 0, f)) != NULL) {
		// Remove the newline character from the file name.
		file_name[strlen(file_name) - 1] = '\0';

		// Get the file size.
		struct stat st;
		if (stat(file_name, &st) != 0) {
			printf("Error: Could not get file size.\n");
			continue;
		}

		// Open the file.
		int fd = open(file_name, O_RDONLY);
		if (fd == -1) {
			printf("Error: Could not open file.\n");
			continue;
		}

		// Create the backup file.
		char *backup_file_name = malloc(strlen(backup_dir) + strlen(file_name) + 2);
		sprintf(backup_file_name, "%s/%s", backup_dir, file_name);
		int fd_backup = open(backup_file_name, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode);
		if (fd_backup == -1) {
			printf("Error: Could not create backup file.\n");
			free(backup_file_name);
			close(fd);
			continue;
		}

		// Copy the file contents to the backup file.
		char *buffer = malloc(4096);
		int size;
		while ((size = read(fd, buffer, 4096)) > 0) {
			write(fd_backup, buffer, size);
		}

		// Close the files.
		free(buffer);
		close(fd);
		close(fd_backup);

		// Free the backup file name.
		free(backup_file_name);
	}

	// Close the file list.
	fclose(f);

	return 0;
}