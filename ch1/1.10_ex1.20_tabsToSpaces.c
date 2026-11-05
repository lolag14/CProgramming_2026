#include <stdio.h>

#define TABSTOP 8 // Number of columns per tab stop

// replace tabs in input with the proper number of spaces
int main(void)
{
    int c;
    int col = 0;

    while ((c = getchar()) != EOF)
    {
        if (c == '\t')
        {
            int spaces = TABSTOP - (col % TABSTOP);
            for (int i = 0; i < spaces; ++i)
            {
                putchar(' ');
            }
            col += spaces;
        }
        else
        {
            putchar(c);
            if (c == '\n')
            {
                col = 0;
            }
            else
            {
                ++col;
            }
        }
    }
    return 0;
}
