// Removes all characters from s1 that are present in s2.
#include <stdio.h>

void squeeze(char s1[], const char s2[])
{
    int i, j, k;

    for (i = j = 0; s1[i] != '\0'; ++i)
    {
        for (k = 0; s2[k] != '\0' && s1[i] != s2[k]; ++k)
            ;

        if (s2[k] == '\0')
            s1[j++] = s1[i];
    }

    s1[j] = '\0';
}

int main(void)
{
    char s1[] = "hello, world";
    const char s2[] = "aeiou";

    squeeze(s1, s2);
    printf("%s\n", s1);

    return 0;
}
