#include "../Qalqan.h"
#include <stdlib.h>
#include <intrin.h>

#define EX 100

double find_av(int rounds)
{
	double res = 0;
	uint8_t block_et[MINBLOCKLEN], block_ch[MINBLOCKLEN], output_et[MINBLOCKLEN], output_ch[MINBLOCKLEN];
	uint8_t key[MINKEYLEN], rkey[MINBLOCKLEN * RNDS(MINKEYLEN)];

	for (int i = 0;i < MINKEYLEN;i++)
		key[i] = 0x30 + i;

	Kexp(key, MINKEYLEN, MINBLOCKLEN, rkey);

	for (int e = 0;e < EX;e++)
	{
		for (int i = 0;i < MINBLOCKLEN;i++)
			block_ch[i] = block_et[i] = rand();
		encrypt_short(block_et, rkey, MINKEYLEN, MINBLOCKLEN, output_et, rounds);

		for (int byte_pos = 0;byte_pos < MINBLOCKLEN;byte_pos++)
		{
			for (int b = 0;b < 8;b++)
			{
				block_ch[byte_pos] ^= 1u << b;
				encrypt_short(block_ch, rkey, MINKEYLEN, MINBLOCKLEN, output_ch, rounds);
				for (int i = 0;i < MINBLOCKLEN;i++)
				{
					res += __popcnt(output_ch[i] ^ output_et[i]);
				}
				block_ch[byte_pos] ^= 1 << b;
			}
		}
	}
	static const double divizor = EX * MINBLOCKLEN * 8 * MINBLOCKLEN * 8;
	double ret = res / divizor;
	return ret;
}

void avalanche()
{
	double av = 0;
	int rounds = 1;
	srand(0);	// Fixed seed for reproducibility

	for(rounds = 1; rounds < RNDS(MINKEYLEN);rounds++)
	{
		av = find_av(rounds);
		printf("R %d, Av is %f\n", rounds, av);
	}
}