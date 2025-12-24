#include "Qalqan.h"
#include <conio.h>

int main()
{
    if (!testAddRk())
        return 1;
    if(!testInvAddRk())
        return 2;
    if(!testInvSbox())
        return 3;
    if(!testInvLinOp())
        return 4;
    if(!testEncDec())
        return 5;
    if(!testEtalon())
        return 6;
    printf("Tests finished!\n");

    char cmd = '?';
    FILE* f;
    int blen_vals[3] = { 16, 32, 64 };
    while (cmd != 'x' && cmd != 'X')
    {
        switch (cmd)
        {
        case '?':
            printf("Options:\n l - little test vectors generation" \
                "\n f - full test vectors generation" \
                "\n s - encryption speed test" \
                "\n k - key expansion speed test" \
                "\n g - generate file for statistical tests" \
                "\n a - avalanche test" \
                "\n ? - help" \
                "\n x - exit\n");
            break;
        case 'l':
        case 'L':
			f = fopen("testv.txt", "w");
            if (f == NULL)
            {
                printf("Error: can not open testv.txt.");
                break;
            }
			ShortTestVectors(f);
			fclose(f);
			printf("Little tests vectors saved at testv.txt!\n");
            break;
        case 'f':
        case 'F':
            f = fopen("testc.txt", "w");
            if (f == NULL)
            {
                printf("Error: can not open testc.txt.");
                break;
            }
            ETestVectors(f);
            fclose(f);
            printf("Full tests vectors saved at testc.txt!\n");
            break;
        case 's':
        case 'S':
            printf("Encryption speed (10000000 iterations):\n");
            for (int klen = MINKEYLEN; klen <= MAXKEYLEN; klen += KEYLENSTEP)
            {
                for (int blen_ind = 0; blen_ind < 3; blen_ind++)
                {
                    int blen = blen_vals[blen_ind];
                    printf("Klen %3d, Blen %d:\t", klen, blen);
                    printf("%6.6f ms\n", SpeedTestEnc(encrypt, klen, blen));
                }
            }
            break;
        case 'k':
        case 'K':
            printf("Key expansion speed (10000000 iterations):\n");
            for (int klen = MINKEYLEN; klen <= MAXKEYLEN; klen += KEYLENSTEP)
            {
                for (int blen_ind = 0; blen_ind < 3; blen_ind++)
                {
                    int blen = blen_vals[blen_ind];
                    printf("Klen %3d, Blen %d:\t", klen, blen);
                    printf(" %6.6f ms\n", SpeedTestKexp(Kexp, klen, blen));
                }
            }
            break;
        case 'g':
        case 'G':
            printf("Generating files for statistical tests...\n");
            GenStatFiles();
            break;
        case 'a':
        case 'A':
            printf("Avalanche effect:\n");
            avalanche();
            break;
        default:
            printf("Unknown command.\n\n");
            cmd = '?';
            break;
        }
        cmd = _getch();
    }
    return 0;
}