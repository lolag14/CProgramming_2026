// Shows that a[i] and *(pa + i) are the same, and that "char s[]" and "char *s" parameters are equivalent.
#include <stdio.h>

// Returns the length of string s by walking with a pointer.
int strlen_ptr(char *s)
{
    char *p = s;

    while (*p != '\0')
        p++;
    return (int)(p - s); // Pointer subtraction gives the number of elements
}

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    int *pa;
    int i;

    pa = &a[0]; // Same as pa = a
    for (i = 0; i < 5; i++)
        printf("a[%d]=%d  *(pa+%d)=%d  *(a+%d)=%d\n", i, a[i], i, *(pa + i), i, *(a + i));

    pa++; // Legal: pa is a variable (a++ would be illegal)
    printf("after pa++, *pa = %d\n", *pa);

    printf("strlen_ptr(\"hello, world\") = %d\n", strlen_ptr("hello, world"));
    printf("strlen_ptr(&\"hello\"[2])     = %d\n", strlen_ptr(&"hello"[2])); // Part of an array
    return 0;
}
