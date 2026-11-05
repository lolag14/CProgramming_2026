#include <stdio.h>
#include <ctype.h>

// Converts a hexadecimal string to its integer equivalent.
int htoi(const char s[])
{
    int i = 0, n = 0;

    // Skip optional 0x or 0X
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        i = 2;

    for (; s[i] != '\0'; ++i)
    {
        if (s[i] >= '0' && s[i] <= '9')
            n = 16 * n + (s[i] - '0');
        else if (s[i] >= 'a' && s[i] <= 'f')
            n = 16 * n + (s[i] - 'a' + 10);
        else if (s[i] >= 'A' && s[i] <= 'F')
            n = 16 * n + (s[i] - 'A' + 10);
        else
            break; // Stop at first non-hex digit
    }
    return n;
}

int main()
{
    printf("htoi('84ada') = %d\n", htoi("84ada"));
    printf("htoi('f') = %d\n", htoi("f"));
    printf("htoi('F0') = %d\n", htoi("F0"));
    printf("htoi('12fab') = %d\n", htoi("12fab"));
    return 0;
}
