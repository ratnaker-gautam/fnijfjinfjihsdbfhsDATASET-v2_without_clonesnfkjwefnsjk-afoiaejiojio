//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BARON_DATA_MAGIC_NUMBER 0xBEEF0011

typedef struct CuriousData {
    unsigned int magic_number;
    char name[32];
    unsigned int checksum;
    char data[1024];
} CuriousData;

void curious_data_init(CuriousData* curious_data, const char* name) {
    curious_data->magic_number = BARON_DATA_MAGIC_NUMBER;
    strcpy(curious_data->name, name);
    curious_data->checksum = 0;
}

unsigned int curious_data_append(CuriousData* curious_data, const void* data, size_t size) {
    size_t data_len = strlen((const char*)data);

    if (curious_data->checksum + size > 0xFFFF) {
        fprintf(stderr, "Checksum overflow! Data too long.\n");
        return 0;
    }

    memcpy(curious_data->data + curious_data->checksum, data, size);
    curious_data->checksum += size + data_len;

    return size;
}

void curious_data_calculate_checksum(CuriousData* curious_data) {
    unsigned char byte;
    unsigned int index;

    for (index = 0; index < curious_data->checksum; ++index) {
        byte = curious_data->data[index];
        curious_data->checksum = (curious_data->checksum << 8) ^ byte;
    }
}

int main(void) {
    CuriousData curious_data;
    char message[] = "Greetings, esteemed colleagues! Today, I shall calculate the checksum of my data.";

    curious_data_init(&curious_data, "Baron von Data's Curious Checksum Calculator");

    curious_data_append(&curious_data, message, strlen(message));

    printf("Data appended: %s\n", curious_data.name);
    printf("Data length: %d\n", (int)curious_data.checksum);

    curious_data_calculate_checksum(&curious_data);

    printf("Calculated checksum: 0x%04X\n", (unsigned int)curious_data.checksum);

    return EXIT_SUCCESS;
}