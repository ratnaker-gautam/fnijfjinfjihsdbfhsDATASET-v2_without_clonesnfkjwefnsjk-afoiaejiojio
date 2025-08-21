//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define QR_VERSION   2                                  // QR code version
#define QR_SIZE     (QR_VERSION * 4 + 17)              // QR code size
#define QR_DATA_MAX (QR_SIZE - 17) ^ 2                 // Maximum data capacity

#define QR_ECC_LEVEL 0                                  // ECC level

static const char qr_alphanumeric_table[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F',
    'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V',
    'W', 'X', 'Y', 'Z', ' ', '$', '%', '*', '+', '-', '.', '/', ':'
};

static const char *qr_ecc_table[] = {
    "L", "M", "Q", "H"
};

static const int qr_ecc_bits[] = {
    7, 10, 13, 17
};

static const int qr_ecc_blocks[] = {
    1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 2, 2, 1, 2, 2, 4,
    1, 1, 2, 2, 1, 2, 4, 4, 2, 4, 4, 4, 2, 4, 6, 5,
    1, 1, 2, 2, 2, 4, 4, 4, 2, 5, 5, 5, 2, 5, 7, 8
};

static int qr_get_num_data_bits()
{
    return QR_DATA_MAX * 8;
}

static int qr_get_num_ecc_bits()
{
    return qr_ecc_bits[QR_ECC_LEVEL];
}

static int qr_get_num_codewords()
{
    return qr_get_num_data_bits() + qr_get_num_ecc_bits();
}

static int qr_get_num_blocks()
{
    return qr_ecc_blocks[QR_ECC_LEVEL * 4 + QR_VERSION - 1];
}

static int qr_get_data_codewords_per_block()
{
    return floor((double)qr_get_num_data_bits() / (double)qr_get_num_blocks());
}

static int qr_get_ecc_codewords_per_block()
{
    return floor((double)qr_get_num_ecc_bits() / (double)qr_get_num_blocks());
}

static int qr_get_total_codewords_per_block()
{
    return qr_get_data_codewords_per_block() + qr_get_ecc_codewords_per_block();
}

static int qr_get_padding_bits()
{
    return 4 * QR_VERSION;
}

static int qr_get_buffer_size()
{
    return qr_get_num_codewords() * 8 / 5;
}

static void qr_init_buffer(unsigned char *buffer, size_t size)
{
    memset(buffer, 0, size);
}

static void qr_set_buffer_bit(unsigned char *buffer, size_t index, int bit)
{
    buffer[index / 8] |= (bit << (7 - (index % 8)));
}

static int qr_get_buffer_bit(const unsigned char *buffer, size_t index)
{
    return (buffer[index / 8] >> (7 - (index % 8))) & 1;
}


int main()
{
    unsigned char buffer[qr_get_buffer_size()];
    char data[] = "Hello, world!";

    // Initialize the buffer
    qr_init_buffer(buffer, sizeof(buffer));

    // Convert the data to QR code bitstream
    int data_index = 0;
    int buffer_index = 0;
    while (data[data_index] != '\0') {
        char c = data[data_index];
        int bits;
        
        if (c >= '0' && c <= '9') {
            bits = c - '0';
        } else if (c >= 'A' && c <= 'Z') {
            bits = c - 'A' + 10;
        } else if (c == ' ') {
            bits = 36;
        } else if (c == '$') {
            bits = 37;
        } else if (c == '%') {
            bits = 38;
        } else if (c == '*') {
            bits = 39;
        } else if (c == '+') {
            bits = 40;
        } else if (c == '-') {
            bits = 41;
        } else if (c == '.') {
            bits = 42;
        } else if (c == '/') {
            bits = 43;
        } else if (c == ':') {
            bits = 44;
        } else {
            // Invalid character
            return -1;
        }

        for (int i = 0; i < 5; i++) {
            qr_set_buffer_bit(buffer, buffer_index++, (bits >> (4 - i)) & 1);
        }

        data_index++;
    }

    // Add padding bits
    for (int i = 0; i < qr_get_padding_bits(); i++) {
        qr_set_buffer_bit(buffer, buffer_index++, 0);
    }

    // Generate ECC codewords
    int num_blocks = qr_get_num_blocks();
    int data_codewords_per_block = qr_get_data_codewords_per_block();
    int ecc_codewords_per_block = qr_get_ecc_codewords_per_block();
    int total_codewords_per_block = qr_get_total_codewords_per_block();
    for (int block = 0; block < num_blocks; block++) {
        unsigned char ecc_buffer[ecc_codewords_per_block];
        memset(ecc_buffer, 0, sizeof(ecc_buffer));

        for (int i = 0; i < data_codewords_per_block; i++) {
            for (int j = 0; j < 8; j++) {
                ecc_buffer[j] = (ecc_buffer[j] << 1) | qr_get_buffer_bit(buffer, block * total_codewords_per_block + i * 8 + j);
            }
        }

        for (int i = 0; i < ecc_codewords_per_block; i++) {
            int ecc_codeword = 0;
            for (int j = 0; j < 8; j++) {
                ecc_codeword = (ecc_codeword << 1) | (ecc_buffer[j] >> j);
                ecc_buffer[j] = (ecc_buffer[j] << 1);
            }

            for (int j = 0; j < 8; j++) {
                if (ecc_codeword & (1 << (7 - j))) {
                    for (int k = 0; k < total_codewords_per_block; k++) {
                        int bit_index = block * total_codewords_per_block + data_codewords_per_block * 8 + i * 8 + j + k;
                        int bit = qr_get_buffer_bit(buffer, bit_index);
                        qr_set_buffer_bit(buffer, bit_index, bit ^ 1);
                    }
                }
            }
        }
    }

    // Output the QR code as a text representation
    for (int y = 0; y < QR_SIZE; y++) {
        for (int x = 0; x < QR_SIZE; x++) {
            printf("%c", qr_get_buffer_bit(buffer, y * QR_SIZE + x) ? '#' : ' ');
        }
        printf("\n");
    }

    return 0;
}