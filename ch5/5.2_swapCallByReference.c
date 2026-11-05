// Compares call by value (swap_wrong) with call by reference (swap) using pointers.
#include <stdio.h>

// Only swaps the local copies, so the caller sees no change.
void swap_wrong(int x, int y)
{
    int temp;

    temp = x;
    x = y;
    y = temp;
}

// Interchanges *px and *py.
void swap(int *px, int *py)
{
    int temp;

    temp = *px;
    *px = *py;
    *py = temp;
}

int main(void)
{
    int a = 1, b = 2;

    swap_wrong(a, b);
    printf("after swap_wrong(a, b): a=%d b=%d\n", a, b); // unchanged
    swap(&a, &b);                                        // pass addresses
    printf("after swap(&a, &b):     a=%d b=%d\n", a, b); // a=2 b=1
    return 0;
}
