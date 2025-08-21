//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_VALUE_LENGTH 1024
#define MAX_VALUE_COUNT 1000
#define MAX_VALUE_NAME_LENGTH 64
#define MAX_VALUE_DATA_LENGTH 4096
#define MAX_VALUE_DATA_SIZE (MAX_VALUE_DATA_LENGTH + 1)

typedef struct {
    char name[MAX_VALUE_NAME_LENGTH];
    char data[MAX_VALUE_DATA_LENGTH];
    size_t data_size;
} Value;

typedef struct {
    Value values[MAX_VALUE_COUNT];
    size_t value_count;
} Data;

void data_initialize(Data* data) {
    data->value_count = 0;
}

int data_add_value(Data* data, const char* name, const char* data_str) {
    if (data->value_count >= MAX_VALUE_COUNT) {
        return -1;
    }

    Value* value = &data->values[data->value_count];
    strncpy(value->name, name, MAX_VALUE_NAME_LENGTH);
    strncpy(value->data, data_str, MAX_VALUE_DATA_LENGTH);
    value->data_size = strlen(value->data);

    data->value_count++;
    return 0;
}

void data_print_values(const Data* data) {
    for (size_t i = 0; i < data->value_count; i++) {
        printf("Name: %s\nData: %s\nData Size: %zu\n",
               data->values[i].name,
               data->values[i].data,
               data->values[i].data_size);
    }
}

int main() {
    Data data;
    data_initialize(&data);

    if (data_add_value(&data, "example_name", "example_data")!= 0) {
        printf("Error: Unable to add value.\n");
        return 1;
    }

    data_print_values(&data);

    return 0;
}