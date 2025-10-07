/**********************************************\
*
*  Swap bytes utility.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

bool needsBytesSwapped()
{
    union
    {
        int testWord;
        char testByte[sizeof(int)];
    } endianTest;

    endianTest.testWord = 1;

    return endianTest.testByte[0] != 1;
}

template <class T>
inline void swapBytes(T& s)
{
    if (sizeof(T) == 1)
    {
        return;
    }

    T d = s;
    auto src = (unsigned char*)&s;
    auto dst = &(((unsigned char*)&d)[sizeof(T) - 1]);

    for (unsigned i = 0; i < sizeof(T); i++)
    {
        *(src++) = *(dst--);
    }
}
