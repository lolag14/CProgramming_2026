// Writes strcpy and strcmp with pointers, and compares a char array with a char pointer.
#include <stdio.h>

// Copies t to s, pointer version.
void mystrcpy(char *s, char *t)
{
    while ((*s++ = *t++) != '\0') // Copy, then advance both pointers
        ;
}

// Returns <0 if s<t, 0 if s==t, >0 if s>t.
int mystrcmp(char *s, char *t)
{
    for (; *s == *t; s++, t++)
        if (*s == '\0')
            return 0;
    return *s - *t;
}

int main(void)
{
    char amessage[] = "now is the time"; // An array
    char *pmessage = "now is the time";  // A pointer
    char copy[50];

    amessage[0] = 'N'; // OK: array elements can change
    printf("amessage = %s\npmessage = %s\n", amessage, pmessage);

    mystrcpy(copy, pmessage);
    printf("copy     = %s\n", copy);

    printf("mystrcmp(\"abc\", \"abd\") = %d\n", mystrcmp("abc", "abd")); // Negative
    printf("mystrcmp(\"abc\", \"abc\") = %d\n", mystrcmp("abc", "abc")); // 0
    printf("mystrcmp(\"b\", \"a\")     = %d\n", mystrcmp("b", "a"));     // Positive
    return 0;
}
