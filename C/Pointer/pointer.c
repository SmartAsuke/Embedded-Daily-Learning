#include <stdio.h>

int main()
{
    int i = 666;
    int m = 999;

    int const* p1 = &i;
    int *const p2 = &i;

    printf("%d\n", *p1);
    p1 = &m;
    printf("%d\n", *p1);
    printf("%d\n", *p2);
    *p2 = 888;
    printf("%d\n", *p2);
    
    return 0;
}
