#include <ctype.h>
#include <stdio.h>

int main(void)
{
    int character;
    int count;
    unsigned long long histogram[256] = {0};

    while ((character = getchar()) != EOF)
    {
        ++histogram[(unsigned char)character];
    }

    for (character = 0; character < 256; ++character)
    {
        if (histogram[character] > 0 && isprint((unsigned char)character))
        {
            printf("%c   :   ", character);
            for (count = 0; count < histogram[character]; ++count)
            {
                putchar('*');
            }
            putchar('\n');
        }
    }

    return 0;
}
