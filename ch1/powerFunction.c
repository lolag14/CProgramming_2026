#include <stdio.h>

int power(int base, int n);

/* Test the power function for i = 0, 1, ..., 9. */
int main()
{
    int i;

    for (i = 0; i < 10; ++i)
    {
        printf("%d\t%d\t%d\n", i, power(2, i), power(-3, i));
    }
    return 0;
}

/* power: raise base to n-th power; n >= 0
   n is a copy of the caller's value */
int power(int base, int n)
{
    int p;

    for (p = 1; n > 0; --n)
    {
        p = p * base;
    }
    return p;
}
