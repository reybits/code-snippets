/**********************************************\
*
*  Code snippet from Wesnoth game.
*  Convert utf8 string to unicode.
*  https://github.com/reybits
*
\**********************************************/

typedef unsigned short Uint16;

Uint16* UTF8_to_UNICODE(Uint16* unicode, const char* utf8, unsigned len)
{
    unsigned i, j;
    for (i = 0, j = 0; i < len; i++, j++)
    {
        Uint16 ch = ((const unsigned char*)utf8)[i];
        if (ch >= 0xF0)
        {
            ch = (Uint16)(utf8[i] & 0x07) << 18;
            ch |= (Uint16)(utf8[++i] & 0x3F) << 12;
            ch |= (Uint16)(utf8[++i] & 0x3F) << 6;
            ch |= (Uint16)(utf8[++i] & 0x3F);
        }
        else if (ch >= 0xE0)
        {
            ch = (Uint16)(utf8[i] & 0x0F) << 12;
            ch |= (Uint16)(utf8[++i] & 0x3F) << 6;
            ch |= (Uint16)(utf8[++i] & 0x3F);
        }
        else if (ch >= 0xC0)
        {
            ch = (Uint16)(utf8[i] & 0x1F) << 6;
            ch |= (Uint16)(utf8[++i] & 0x3F);
        }
        unicode[j] = ch;
    }
    unicode[j] = 0;

    return unicode;
}
