/**********************************************\
*
*  Signal handling example.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

#include <cstdio>
#include <cstdlib>
#include <signal.h>

void catch_signal(int signo)
{
    printf("Sig error: %d\n", signo);
    exit(0);
}

int main()
{
    signal(SIGSEGV, catch_signal);

    int* k = nullptr;
    *k = 0;

    printf("No errors.\n");

    return 0;
}
