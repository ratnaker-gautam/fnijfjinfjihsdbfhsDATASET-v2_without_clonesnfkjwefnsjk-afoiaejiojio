//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_MSG_LEN 1024

typedef struct {
    uint8_t *data;
    size_t len;
} buffer;

buffer *read_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    size_t len = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    buffer *buf = malloc(sizeof(buffer));
    if (!buf) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    buf->data = malloc(len);
    if (!buf->data) {
        perror("malloc");
        free(buf);
        fclose(fp);
        return NULL;
    }

    buf->len = fread(buf->data, 1, len, fp);
    if (buf->len != len) {
        perror("fread");
        free(buf->data);
        free(buf);
        fclose(fp);
        return NULL;
    }

    fclose(fp);
    return buf;
}

void write_file(const char *filename, const buffer *buf) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }

    if (fwrite(buf->data, 1, buf->len, fp) != buf->len) {
        perror("fwrite");
    }

    fclose(fp);
}

buffer *encode_message(const buffer *img, const char *msg) {
    if (img->len < MAX_MSG_LEN) {
        fprintf(stderr, "Image is too small to store message\n");
        return NULL;
    }

    buffer *msg_buf = malloc(sizeof(buffer));
    if (!msg_buf) {
        perror("malloc");
        return NULL;
    }

    msg_buf->len = strlen(msg);
    msg_buf->data = malloc(msg_buf->len);
    if (!msg_buf->data) {
        perror("malloc");
        free(msg_buf);
        return NULL;
    }

    memcpy(msg_buf->data, msg, msg_buf->len);

    for (size_t i = 0; i < msg_buf->len; i++) {
        for (size_t j = 0; j < 8; j++) {
            img->data[i * 8 + j] &= 0xFE;
            img->data[i * 8 + j] |= (msg_buf->data[i] >> j) & 0x01;
        }
    }

    free(msg_buf->data);
    free(msg_buf);

    return (buffer *)img;
}

buffer *decode_message(const buffer *img) {
    buffer *msg_buf = malloc(sizeof(buffer));
    if (!msg_buf) {
        perror("malloc");
        return NULL;
    }

    msg_buf->len = img->len / 8;
    msg_buf->data = malloc(msg_buf->len);
    if (!msg_buf->data) {
        perror("malloc");
        free(msg_buf);
        return NULL;
    }

    for (size_t i = 0; i < msg_buf->len; i++) {
        for (size_t j = 0; j < 8; j++) {
            msg_buf->data[i] |= (img->data[i * 8 + j] & 0x01) << j;
        }
    }

    return msg_buf;
}

int main() {
    buffer *img_buf = read_file("image.jpg");
    if (!img_buf) {
        return 1;
    }

    char msg[MAX_MSG_LEN] = "This is a secret message";

    buffer *encoded_img_buf = encode_message(img_buf, msg);
    if (!encoded_img_buf) {
        free(img_buf->data);
        free(img_buf);
        return 1;
    }

    write_file("encoded_image.jpg", encoded_img_buf);

    free(encoded_img_buf->data);
    free(encoded_img_buf);

    buffer *decoded_msg_buf = decode_message(encoded_img_buf);
    if (!decoded_msg_buf) {
        free(img_buf->data);
        free(img_buf);
        return 1;
    }

    printf("Decoded message: %s\n", decoded_msg_buf->data);

    free(decoded_msg_buf->data);
    free(decoded_msg_buf);

    free(img_buf->data);
    free(img_buf);

    return 0;
}