// Versions of strncpy, strncat and strncmp that work on at most the first n characters.
#include <stdio.h>

// Copies at most n characters of t to s, pads with '\0' if t is shorter.
void mystrncpy(char *s, char *t, int n)
{
    while (n > 0 && *t != '\0')
    {
        *s++ = *t++;
        n--;
    }
    while (n-- > 0)
        *s++ = '\0';
}

// Appends at most n characters of t to s, always ends with '\0'.
void mystrncat(char *s, char *t, int n)
{
    while (*s)
        s++;
    while (n-- > 0 && *t != '\0')
        *s++ = *t++;
    *s = '\0';
}

// Compares at most n characters of s and t.
int mystrncmp(char *s, char *t, int n)
{
    for (; n > 0; s++, t++, n--)
    {
        if (*s != *t)
            return *s - *t;
        if (*s == '\0')
            return 0;
    }
    return 0;
}

int main(void)
{
    char buf[50] = "";
    char s[50] = "hello";

    mystrncpy(buf, "programming", 7);
    buf[7] = '\0'; // strncpy does not always add '\0'
    printf("mystrncpy(\"programming\", 7) = \"%s\"\n", buf); // program

    mystrncat(s, ", world!!!", 7);
    printf("mystrncat(\"hello\", \", world!!!\", 7) = \"%s\"\n", s); // hello, world

    printf("mystrncmp(\"abcdef\", \"abcxyz\", 3) = %d\n", mystrncmp("abcdef", "abcxyz", 3)); // 0
    printf("mystrncmp(\"abcdef\", \"abcxyz\", 4) = %d\n", mystrncmp("abcdef", "abcxyz", 4)); // <0
    return 0;
}
