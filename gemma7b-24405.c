//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WATERMARK_SIZE 1024

typedef struct watermark_t {
    char *data;
    int size;
} watermark_t;

int main()
{
    // Create a watermark
    watermark_t watermark;
    watermark.data = malloc(MAX_WATERMARK_SIZE);
     watermark.size = 0;

    // Add some watermarks
    add_watermark("Secret message", &watermark);
    add_watermark("Another secret message", &watermark);

    // Print the watermarks
    print_watermarks(&watermark);

    // Free the watermark memory
    free(watermark.data);

    return 0;
}

void add_watermark(char *message, watermark_t *watermark)
{
    int message_length = strlen(message);
    int new_size = watermark->size + message_length + 1;
     watermark->data = realloc(watermark->data, new_size);
    memcpy(watermark->data + watermark->size, message, message_length);
    watermark->size = new_size;
}

void print_watermarks(watermark_t *watermark)
{
    for (int i = 0; i < watermark->size; i++)
    {
        if (watermark->data[i] != '\0')
        {
            printf("%c ", watermark->data[i]);
        }
    }
    printf("\n");
}