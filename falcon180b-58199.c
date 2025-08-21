//Falcon-180B DATASET v1.0 Category: Encryption ; Style: recursive
#include<stdio.h>
#include<string.h>

// Function to encrypt the message
void encrypt(char message[], int key, int rows, int cols)
{
    // Base case
    if (rows == 1 && cols == 1)
    {
        // Encrypt the message
        message[0] = message[0] + key;
        return;
    }

    // Recursive case
    int mid_row = rows / 2;
    int mid_col = cols / 2;

    // Encrypt the top left half
    encrypt(message, key, mid_row, mid_col);

    // Encrypt the top right half
    encrypt(message + mid_col, key, mid_row, cols - mid_col);

    // Encrypt the bottom left half
    encrypt(message + rows * mid_col, key, rows - mid_row, mid_col);

    // Encrypt the bottom right half
    encrypt(message + rows * cols - cols * mid_col, key, rows - mid_row, cols - mid_col);
}

// Function to decrypt the message
void decrypt(char message[], int key, int rows, int cols)
{
    // Base case
    if (rows == 1 && cols == 1)
    {
        // Decrypt the message
        message[0] = message[0] - key;
        return;
    }

    // Recursive case
    int mid_row = rows / 2;
    int mid_col = cols / 2;

    // Decrypt the top left half
    decrypt(message, key, mid_row, mid_col);

    // Decrypt the top right half
    decrypt(message + mid_col, key, mid_row, cols - mid_col);

    // Decrypt the bottom left half
    decrypt(message + rows * mid_col, key, rows - mid_row, mid_col);

    // Decrypt the bottom right half
    decrypt(message + rows * cols - cols * mid_col, key, rows - mid_row, cols - mid_col);
}

int main()
{
    char message[] = "Hello, World!";
    int key = 3;
    int rows = 4;
    int cols = strlen(message);

    // Encrypt the message
    encrypt(message, key, rows, cols);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, key, rows, cols);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}