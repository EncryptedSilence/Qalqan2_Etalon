#include "../Qalqan.h"
#include <malloc.h>

#define BUFSZ 100000000

int GenCText(const char* fname, void mode(void* buf, void* IV, void* key, size_t len))
{
	FILE* f;
	printf("Gen stat for %s\n", fname);
	if (fopen_s(&f, fname, "wb"))
	{
		printf("fopen %s error\n", fname);
		return 1;
	}
	uint8_t* buf = (uint8_t*)calloc(BUFSZ, sizeof(uint8_t));
	if (buf == NULL)
	{
		printf("Calloc error\n");
		fclose(f);
		return 2;
	}
	uint8_t key[MINKEYLEN], IV[MINBLOCKLEN];
	init(1);
	for (int i = 0; i < MINKEYLEN; i++)
		key[i] = rnext();
	for (int i = 0; i < MINBLOCKLEN; i++)
		IV[i] = rnext();
	mode(buf, IV, key, BUFSZ);
	if (fwrite(buf, sizeof(uint8_t), BUFSZ, f) != BUFSZ)
	{
		printf("fwrite error\n");
	}

	free(buf);
	fclose(f);
	return 0;
}