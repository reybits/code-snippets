/**********************************************\
*
*  Simple OpenGL shader example for Linux X11.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
*  Description:
*  The 'arraysize' template cannot be applied to an ordinary pointer.
*  A compilation error will occur. This protects us from accidental mistakes.
*  If the array suddenly turns into a pointer, it will be impossible to miss
*  the place where its size is calculated.
*
\**********************************************/

#include <unistd.h>

template <class T, size_t N>
constexpr size_t arraysize(const T (&)[N])
{
    return N;
}

int main(int argc, char* argv[])
{
    const size_t size = 100;

    int array_a[size] = { 0 };
    int* array_b = new int[size];

    const size_t size_a = arraysize(array_a); // no problem
    const size_t size_b = arraysize(array_b); // compile error

    delete[] array_b;

    return 0;
}
