//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define BLOCK_SIZE 512

typedef struct {
    char filename[20];
    int blocks;
} FILE_INFO;

typedef struct {
    FILE_INFO file_info;
    char data[MAX_FILE_SIZE];
} FILE_DATA;

FILE_DATA *create_file(char *filename) {
    FILE_DATA *file_data = (FILE_DATA *)malloc(sizeof(FILE_DATA));
    strcpy(file_data->file_info.filename, filename);
    file_data->file_info.blocks = 0;
    memset(file_data->data, 0, MAX_FILE_SIZE);
    return file_data;
}

int read_block(FILE_DATA *file_data, int block_num) {
    if (block_num >= file_data->file_info.blocks) {
        return 0;
    }
    int offset = block_num * BLOCK_SIZE;
    return fread(file_data->data + offset, 1, BLOCK_SIZE, stdin);
}

int write_block(FILE_DATA *file_data, int block_num) {
    if (block_num >= file_data->file_info.blocks) {
        return 0;
    }
    int offset = block_num * BLOCK_SIZE;
    return fwrite(file_data->data + offset, 1, BLOCK_SIZE, stdout);
}

void main() {
    FILE_DATA *file_data = create_file("test.txt");
    int block_num = 0;
    while (1) {
        char command[20];
        printf("Enter command (R/W/Q): ");
        scanf("%s", command);
        if (command[0] == 'R') {
            block_num = atoi(command + 1);
            int bytes_read = read_block(file_data, block_num);
            if (bytes_read == 0) {
                printf("Block not found\n");
            } else {
                printf("Block %d:\n", block_num);
                for (int i = 0; i < BLOCK_SIZE; i++) {
                    if (file_data->data[i + block_num * BLOCK_SIZE]!= 0) {
                        printf("%c", file_data->data[i + block_num * BLOCK_SIZE]);
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
        } else if (command[0] == 'W') {
            block_num = atoi(command + 1);
            char buffer[BLOCK_SIZE];
            printf("Enter data for block %d:\n", block_num);
            fgets(buffer, BLOCK_SIZE, stdin);
            int bytes_written = write_block(file_data, block_num);
            if (bytes_written == 0) {
                printf("Block not found\n");
            } else {
                printf("Block %d written\n", block_num);
            }
        } else if (command[0] == 'Q') {
            break;
        } else {
            printf("Invalid command\n");
        }
    }
    free(file_data);
}