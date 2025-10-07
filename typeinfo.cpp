/**********************************************\
*
*  TypeInfo example.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

#include <cstdio>
#include <typeinfo>

int main()
{
    char x = 1;
    int i = 1;

    printf("type:%s\n", typeid(x + x).name());
    printf("type:%s\n", typeid(x).name());
    printf("type:%s\n", typeid(i).name());

    return 0;
}
