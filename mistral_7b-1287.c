//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: safe
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    uint32_t flags;
    int size;
} MyData;

void set_bit(MyData* data, int bit_index) {
    data->flags |= (1 << bit_index);
}

bool get_bit(const MyData* data, int bit_index) {
    return (data->flags & (1 << bit_index)) != 0;
}

void toggle_bit(MyData* data, int bit_index) {
    data->flags ^= (1 << bit_index);
}

void print_data(const MyData* data) {
    printf("Flags: %08X Size: %d\n", data->flags, data->size);
}

void example_usage() {
    MyData my_data = {0};
    my_data.size = 10;

    set_bit(&my_data, 0);
    set_bit(&my_data, 1);
    set_bit(&my_data, 2);

    printf("Before toggling:\n");
    print_data(&my_data);

    toggle_bit(&my_data, 0);
    toggle_bit(&my_data, 1);

    printf("After toggling:\n");
    print_data(&my_data);
}

int main() {
    example_usage();

    MyData* my_data_ptr = malloc(sizeof(MyData));
    if (my_data_ptr == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return EXIT_FAILURE;
    }

    my_data_ptr->size = 20;

    set_bit(my_data_ptr, 3);
    set_bit(my_data_ptr, 7);

    printf("Data from pointer:\n");
    print_data(my_data_ptr);

    free(my_data_ptr);

    return EXIT_SUCCESS;
}