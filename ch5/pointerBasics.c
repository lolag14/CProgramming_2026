// Shows & (address of) and * (dereference), and traces the pointer exercise fragment.
#include <stdio.h>

int main(void)
{
    int x = 1, y = 2, z[10];
    int *ip; // ip is a pointer to int
    int m = 10, n = 5;
    int *mp, *np;

    ip = &x; // ip now points to x
    y = *ip; // y is now 1
    *ip = 0; // x is now 0
    printf("x=%d y=%d\n", x, y);

    ip = &z[0]; // ip now points to z[0]
    *ip = 5;
    *ip = *ip + 10; // z[0] = 15
    ++*ip;          // z[0] = 16
    (*ip)++;        // z[0] = 17, parentheses needed: *ip++ would move the pointer
    printf("z[0]=%d\n", z[0]);

    // Exercise: trace the fragment (the slide has np = &np, it should be np = &n)
    mp = &m;
    np = &n;
    *mp = *mp + *np; // m = 10 + 5 = 15
    *np = *mp - *np; // n = 15 - 5 = 10
    printf("%d %d\n%d %d\n", m, *mp, n, *np); // 15 15 / 10 10
    return 0;
}
