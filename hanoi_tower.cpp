/**********************************************\
*
*  Hanoi Towers simple implementation.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

/**
 * @brief Solves the Tower of Hanoi problem recursively.
 *
 * @param count  Number of disks to move.
 * @param from   The starting peg (1-3).
 * @param to     The target peg (1-3).
 * @param buffer The auxiliary peg (1-3).
 */
void hanoi_towers(int count, int from, int to, int buffer)
{
    if (count != 0)
    {
        hanoi_towers(count - 1, from, buffer, to);

        // cout << from << " -> " << to << endl;

        hanoi_towers(count - 1, buffer, to, from);
    }
}

int main()
{
    int from = 1;
    int buffer = 2;
    int to = 3;
    int count = 25;

    hanoi_towers(count, from, to, buffer);

    return 0;
}
