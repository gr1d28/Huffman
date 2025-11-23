#include <iostream>
#include <stdio.h>
using namespace std;

int main()
{
    int c = 128;
    // char ch[4] = {'\0', '\0', '\0', '\0'};
    string str;
    printf("%d %d\n", str[0], str[1]);
    cout << str << endl;
    str[0] = -127;
    cout << str << endl;
    for(int i = 0; i < 8; i++)
    {
        printf("%d", ((str[0] & c) >> (7 - i)));
        c = c / 2;
    }
    printf("\n");
    // ch[0] = -48;
    // ch[1] = -97;
    // cout << ch << endl;
    return 0;
}