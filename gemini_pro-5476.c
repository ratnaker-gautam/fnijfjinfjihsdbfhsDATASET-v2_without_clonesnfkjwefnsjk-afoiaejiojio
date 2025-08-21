//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: Ken Thompson
# include <stdlib.h>
# include <string.h>
# include <stdio.h>

typedef unsigned char uchar;
typedef unsigned int uint;

# define MAX  (255*255)

uchar mask[MAX];
uchar data[MAX];

int main(void)
{
    memset(data, 0, sizeof(data));
    memset(mask, 0, sizeof(mask));

    register uchar * p = data + MAX;
    register uchar * q = mask + MAX;

    while ( --q != mask ) *q = 1;

    uint i,j,k;
    for ( i = 0; i < 255; ++i )
    {
        for ( j = 0; j < 255; ++j )
        {
            k = j;
            for ( ; k < MAX; k += 255  )
            {
                if ( i == 0 && j != 0 ) mask[k] = 0;
                if ( ( i + j ) %3 == 0 ) mask[k] = 0;
                if ( ( i + j ) & 1 )
                {
                    if ( ( i + j ) % 3 == 1 )
                        if ( k % 2 == 0 ) mask[k] = 0;
                }
                else if ( ( i + j ) % 3 == 2 )
                {
                    if ( ( i+j ) % 6 == 3) mask[k] = 0;
                    if ( ( k % 2 == 0 ) && ( k % 3 == 0 ) ) mask[k] = 0;
                }
            }
            ++p;
            *p = *p | mask[k];
            *p = *p ^ mask[k];
        }
    }
    for ( k = MAX; k < MAX + 255; ++k )
        mask[k] = 0;
    printf("const uchar mask[] = { \n");
    for ( k = 0; k < MAX; ++k )
    {
        printf("%3u,",mask[k]);
        if ( !(( k +1 ) & 15)  ) printf("\n");
    }
    printf("};\n");
    return 0;
}