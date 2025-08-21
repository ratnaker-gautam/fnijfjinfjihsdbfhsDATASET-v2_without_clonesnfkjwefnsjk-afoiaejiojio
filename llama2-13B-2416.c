//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define PHONE_BOOK_SIZE (1024 * 1024)
#define PHONE_BOOK_NAME "phone_book.db"

struct phone_book {
    char name[50];
    char number[20];
};

int main(void) {
    // Load the phone book from file
    int fd = open(PHONE_BOOK_NAME, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open phone book file");
        return 1;
    }

    // Map the file into memory
    void *addr = mmap(NULL, PHONE_BOOK_SIZE, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (addr == MAP_FAILED) {
        perror("Failed to map phone book file into memory");
        close(fd);
        return 1;
    }

    // Get the address of the phone book struct
    struct phone_book *phone_book = (struct phone_book *)addr;

    // Iterate over the phone book entries
    for (int i = 0; i < PHONE_BOOK_SIZE / sizeof(struct phone_book); i++) {
        struct phone_book *entry = phone_book + i;

        // Print the name and number
        printf("%s: %s\n", entry->name, entry->number);
    }

    // Unmap the file from memory
    munmap(addr, PHONE_BOOK_SIZE);

    // Close the file descriptor
    close(fd);

    return 0;
}