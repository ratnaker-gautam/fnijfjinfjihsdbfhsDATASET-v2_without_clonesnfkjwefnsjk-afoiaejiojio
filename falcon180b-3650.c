//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BLOCKS 1000
#define BLOCK_SIZE 4096

typedef struct {
    int block_num;
    int is_used;
    time_t timestamp;
} block_t;

block_t blocks[MAX_BLOCKS];
int num_blocks = 0;

void init() {
    memset(blocks, 0, sizeof(blocks));
    num_blocks = 0;
}

int is_block_free(int block_num) {
    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].block_num == block_num &&!blocks[i].is_used) {
            return 1;
        }
    }
    return 0;
}

int alloc_block() {
    for (int i = 0; i < num_blocks; i++) {
        if (!blocks[i].is_used) {
            blocks[i].is_used = 1;
            blocks[i].timestamp = time(NULL);
            return blocks[i].block_num;
        }
    }
    if (num_blocks >= MAX_BLOCKS) {
        return -1;
    }
    blocks[num_blocks].block_num = num_blocks * BLOCK_SIZE;
    blocks[num_blocks].is_used = 1;
    blocks[num_blocks].timestamp = time(NULL);
    num_blocks++;
    return blocks[num_blocks - 1].block_num;
}

int free_block(int block_num) {
    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].block_num == block_num) {
            blocks[i].is_used = 0;
            return 1;
        }
    }
    return 0;
}

int main() {
    init();

    int choice;
    do {
        printf("1. Allocate block\n");
        printf("2. Free block\n");
        printf("3. Print block usage\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int block_num = alloc_block();
            if (block_num!= -1) {
                printf("Allocated block %d\n", block_num);
            }
            break;
        case 2:
            int free_block_num;
            printf("Enter block number to free: ");
            scanf("%d", &free_block_num);
            free_block(free_block_num);
            break;
        case 3:
            printf("Block usage:\n");
            for (int i = 0; i < num_blocks; i++) {
                if (blocks[i].is_used) {
                    printf("%d (timestamp: %ld)\n", blocks[i].block_num, blocks[i].timestamp);
                }
            }
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}