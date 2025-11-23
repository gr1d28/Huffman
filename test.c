#include <stdio.h>

int main()
{
    char ch = -127;
    while(ch < 127)
    {
        printf("%d: %c", ch, ch);
        ch++;
    }
    return 0;
}