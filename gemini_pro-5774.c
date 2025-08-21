//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INODES 1024
#define MAX_BLOCKS 1024
#define MAX_SIZE 1024

typedef struct {
	unsigned int inode;
	unsigned int block;
	unsigned int size;
} inode_block_t;

typedef struct {
	unsigned int inode;
	char name[MAX_SIZE];
} inode_name_t;

typedef struct {
	unsigned int block;
	char data[MAX_SIZE];
} block_data_t;

inode_block_t inode_block[MAX_INODES];
inode_name_t inode_name[MAX_INODES];
block_data_t block_data[MAX_BLOCKS];

int main() {
	unsigned int i, j, k;
	char command[MAX_SIZE];
	char arg1[MAX_SIZE];
	char arg2[MAX_SIZE];
	char arg3[MAX_SIZE];

	// Initialize the file system
	for (i = 0; i < MAX_INODES; i++) {
		inode_block[i].inode = 0;
		inode_block[i].block = 0;
		inode_block[i].size = 0;
		inode_name[i].inode = 0;
		strcpy(inode_name[i].name, "");
	}

	for (i = 0; i < MAX_BLOCKS; i++) {
		block_data[i].block = 0;
		strcpy(block_data[i].data, "");
	}

	// Main loop
	while (1) {
		// Get the command
		printf("> ");
		fgets(command, MAX_SIZE, stdin);

		// Parse the command
		sscanf(command, "%s %s %s", arg1, arg2, arg3);

		// Create a new file
		if (strcmp(arg1, "create") == 0) {
			// Check if the file already exists
			for (i = 0; i < MAX_INODES; i++) {
				if (strcmp(inode_name[i].name, arg2) == 0) {
					printf("File already exists\n");
					break;
				}
			}

			// Create a new inode for the file
			for (i = 0; i < MAX_INODES; i++) {
				if (inode_block[i].inode == 0) {
					inode_block[i].inode = i;
					inode_block[i].size = 0;
					strcpy(inode_name[i].name, arg2);
					break;
				}
			}

			// Create a new block for the file
			for (i = 0; i < MAX_BLOCKS; i++) {
				if (block_data[i].block == 0) {
					block_data[i].block = i;
					strcpy(block_data[i].data, "");
					inode_block[i].block = i;
					break;
				}
			}

			printf("File created\n");
		}

		// Write to a file
		else if (strcmp(arg1, "write") == 0) {
			// Check if the file exists
			for (i = 0; i < MAX_INODES; i++) {
				if (strcmp(inode_name[i].name, arg2) == 0) {
					break;
				}
			}

			// Check if the file is open
			if (inode_block[i].inode == 0) {
				printf("File is not open\n");
				break;
			}

			// Get the data to write
			strcpy(block_data[inode_block[i].block].data, arg3);

			printf("Data written to file\n");
		}

		// Read from a file
		else if (strcmp(arg1, "read") == 0) {
			// Check if the file exists
			for (i = 0; i < MAX_INODES; i++) {
				if (strcmp(inode_name[i].name, arg2) == 0) {
					break;
				}
			}

			// Check if the file is open
			if (inode_block[i].inode == 0) {
				printf("File is not open\n");
				break;
			}

			// Get the data from the file
			printf("%s\n", block_data[inode_block[i].block].data);
		}

		// Delete a file
		else if (strcmp(arg1, "delete") == 0) {
			// Check if the file exists
			for (i = 0; i < MAX_INODES; i++) {
				if (strcmp(inode_name[i].name, arg2) == 0) {
					break;
				}
			}

			// Check if the file is open
			if (inode_block[i].inode == 0) {
				printf("File is not open\n");
				break;
			}

			// Delete the file
			inode_block[i].inode = 0;
			inode_block[i].block = 0;
			inode_block[i].size = 0;
			strcpy(inode_name[i].name, "");
			block_data[inode_block[i].block].block = 0;
			strcpy(block_data[inode_block[i].block].data, "");

			printf("File deleted\n");
		}

		// Quit the program
		else if (strcmp(arg1, "quit") == 0) {
			break;
		}

		// Unknown command
		else {
			printf("Unknown command\n");
		}
	}

	return 0;
}