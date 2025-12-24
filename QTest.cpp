#include "Qalqan.h"
 #include <Windows.h>
 #include <profileapi.h>
 #include <iostream>

 #define COUNT 10000000

double PCFreq = 1;
LONGLONG CounterStart;

void StartCounter()
{
	LARGE_INTEGER li;
	if (!QueryPerformanceFrequency(&li)) {
		printf("QueryPerformanceFrequency failed!\n");
		return;
	}

	PCFreq = double(li.QuadPart) / 1000.0;

	QueryPerformanceCounter(&li);
	CounterStart = li.QuadPart;
}
double GetCounter()
{
	LARGE_INTEGER li;
	QueryPerformanceCounter(&li);
	return double(li.QuadPart - CounterStart) / PCFreq;
}
double SpeedTestKexp(void f(uint8_t*, int, int, uint8_t*), int klen, int blen)
{
	uint8_t key[MAXKEYLEN], rkey[RNDS(MAXKEYLEN) * MAXBLOCKLEN];
	for (int i = 0; i < MAXKEYLEN; i++)
		key[i] = i;
	StartCounter();
	for (int i = 0; i < COUNT; i++)
	{
		f(key, klen, blen, rkey);
	}
	double r = GetCounter();
	return r;
}
double SpeedTestEnc(void f(uint8_t*, uint8_t*, int, int, uint8_t*), int klen, int blen)
{
	uint8_t key[MAXKEYLEN], rkey[RNDS(MAXKEYLEN) * MAXBLOCKLEN], block[MAXBLOCKLEN] = { 0 }, res[MAXBLOCKLEN];
	for (int i = 0; i < MAXKEYLEN; i++)
		key[i] = i;
	Kexp(key, klen, blen, rkey);
	StartCounter();
	for (int i = 0; i < COUNT; i++)
	{
		f(block, rkey, klen, blen, res);
	}
	double r = GetCounter();
	return r;
}