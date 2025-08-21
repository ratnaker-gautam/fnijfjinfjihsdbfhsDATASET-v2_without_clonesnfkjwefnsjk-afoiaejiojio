//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(1)
typedef struct {
    char header[4];
    int length;
    char data[100];
    char checksum[4];
} MyData;
#pragma pack()

void calculate_checksum(MyData* data) {
    unsigned char sum = 0;
    for (int i = 0; i < sizeof(MyData) - 4; ++i) {
        sum += *(unsigned char*)(data + i);
    }
    for (int i = 0; i < 4; ++i) {
        sum += data->checksum[i];
    }
    memset(data->checksum, sum & 0xFF, 4);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* in_file = fopen(argv[1], "rb");
    if (in_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE* out_file = fopen(argv[2], "wb");
    if (out_file == NULL) {
        fclose(in_file);
        perror("Error opening output file");
        return 1;
    }

    MyData input_data;
    MyData output_data;

    while (fread(&input_data, sizeof(MyData), 1, in_file) > 0) {
        calculate_checksum(&input_data);
        fwrite(&input_data, sizeof(MyData), 1, out_file);
    }

    fclose(in_file);
    fclose(out_file);

    return 0;
}