//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char message[] = "My heart knows no bounds, my love, a secret hidden in this code.";
    char image[] = "my_picture.jpg";

    // Convert the message into a binary array
    unsigned char data[1024];
    int i = 0;
    for (i = 0; i < strlen(message); i++)
    {
        data[i] = message[i] & 0xFF;
    }

    // Embed the secret data into the image
    FILE* file = fopen(image, "rb");
    fseek(file, 0, SEEK_SET);
    unsigned char buffer[1024];
    int j = 0;
    while (fread(buffer, 1, 1024, file) > 0)
    {
        for (i = 0; i < 1024; i++)
        {
            if (j < strlen(message))
            {
                buffer[i] ^= data[j] & 0xFF;
                j++;
            }
        }
        fwrite(buffer, 1, 1024, file);
    }
    fclose(file);

    // Print the secret message
    FILE* f = fopen(image, "rb");
    fseek(f, 0, SEEK_SET);
    unsigned char b[1024];
    fread(b, 1, 1024, f);
    int k = 0;
    for (i = 0; i < strlen(message); i++)
    {
        printf("%c", (b[k] ^ 0xFF) & 0xFF);
        k++;
    }
    fclose(f);

    return 0;
}