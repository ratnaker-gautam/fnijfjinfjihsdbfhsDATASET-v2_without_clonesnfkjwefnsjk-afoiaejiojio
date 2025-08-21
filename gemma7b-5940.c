//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char *msg = "This is a secret message";
    char **img = (char **)malloc(1024 * sizeof(char *));
    int i, j, w, h;

    // Read image
    img = read_image("image.jpg");

    // Hide message in image
    hide_message(img, msg);

    // Save modified image
    save_image("image_modified.jpg", img);

    return 0;
}

void read_image(char **img, char *filename)
{
    FILE *fp;
    fp = fopen(filename, "rb");
    img = (char **)malloc(1024 * sizeof(char *));
    fread(img, 1024, 1, fp);
    fclose(fp);
    return img;
}

void hide_message(char **img, char *msg)
{
    int i, j, w, h, msg_len = strlen(msg);
    w = img[0][0] & 0xFF;
    h = img[0][1] & 0xFF;
    for (i = 0; i < h; i++)
    {
        for (j = 0; j < w; j++)
        {
            img[i][j] ^= msg[i * w + j] & 0xFF;
        }
    }
    return;
}

void save_image(char *filename, char **img)
{
    FILE *fp;
    fp = fopen(filename, "wb");
    fwrite(img, 1024, 1, fp);
    fclose(fp);
    return;
}