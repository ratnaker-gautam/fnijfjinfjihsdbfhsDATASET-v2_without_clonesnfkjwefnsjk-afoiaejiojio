//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SECRET_LEN 1024

int main()
{
    char secret_msg[MAX_SECRET_LEN];
    char cover_img[MAX_SECRET_LEN];
    int secret_len;

    // Get the secret message from the user
    printf("Enter the secret message: ");
    scanf("%s", secret_msg);

    // Get the cover image from the user
    printf("Enter the cover image file name: ");
    scanf("%s", cover_img);

    // Calculate the secret message length
    secret_len = strlen(secret_msg) + 1;

    // Hide the secret message in the cover image
    hide_secret(secret_msg, secret_len, cover_img);

    // Print a confirmation message
    printf("Secret message hidden successfully.\n");

    return 0;
}

void hide_secret(char *secret_msg, int secret_len, char *cover_img)
{
    // Open the cover image file
    FILE *fp = fopen(cover_img, "rb");

    // Read the cover image data
    unsigned char *img_data = (unsigned char *)fread(fp, 1, MAX_SECRET_LEN, fp);

    // Calculate the offset for the secret message
    int offset = rand() % (img_data[0] + img_data[1]);

    // Hide the secret message in the cover image
    for (int i = 0; i < secret_len; i++)
    {
        img_data[offset] = (img_data[offset] & 0xFC) | secret_msg[i];
        offset++;
    }

    // Close the cover image file
    fclose(fp);

    // Write the modified cover image data to a file
    fp = fopen(cover_img, "wb");
    fwrite(img_data, 1, MAX_SECRET_LEN, fp);
    fclose(fp);
}