#include "../Qalqan.h"
#include <memory.h>

void CFB(void* buf, void* IV, void* key, size_t len)
{
	uint8_t tmp[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
	uint8_t* pbuf = (uint8_t*)buf;
	Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
	memcpy(tmp, IV, MINBLOCKLEN);
	for (size_t i = 0; i < len; i += MINBLOCKLEN)
	{
		encrypt(tmp, rkey, MINKEYLEN, MINBLOCKLEN, tmp);
		for (int j = 0; j < MINBLOCKLEN; j++)
			tmp[j] ^= pbuf[i + j];
		memcpy(pbuf + i, tmp, MINBLOCKLEN);
	}
}

void CBC(void* buf, void* IV, void* key, size_t len)
{
	uint8_t tmp[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
	uint8_t* pbuf = (uint8_t*)buf;
	Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
	memcpy(tmp, IV, MINBLOCKLEN);
	for (size_t i = 0; i < len; i += MINBLOCKLEN)
	{
		for (int j = 0; j < MINBLOCKLEN; j++)
			tmp[j] ^= pbuf[i + j];
		encrypt(tmp, rkey, MINKEYLEN, MINBLOCKLEN, tmp);
		memcpy(pbuf + i, tmp, MINBLOCKLEN);
	}
}

void OFB(void* buf, void* IV, void* key, size_t len)
{
	uint8_t tmp[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
	uint8_t* pbuf = (uint8_t*)buf;
	Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
	memcpy(tmp, IV, MINBLOCKLEN);
	for (size_t i = 0; i < len; i += MINBLOCKLEN)
	{
		encrypt(tmp, rkey, MINKEYLEN, MINBLOCKLEN, tmp);
		for (int j = 0; j < MINBLOCKLEN; j++)
			pbuf[i + j] ^= tmp[j];
	}
}

void CTR(void* buf, void* IV, void* key, size_t len)
{
	uint8_t cnt[MINBLOCKLEN] = { 0 }, gamma[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
	uint8_t* pbuf = (uint8_t*)buf;
	uint32_t* pcnt = (uint32_t*)cnt;
	Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
	memcpy(cnt, IV, MINBLOCKLEN);
	for (size_t i = 0; i < len; i += MINBLOCKLEN)
	{
		encrypt(cnt, rkey, MINKEYLEN, MINBLOCKLEN, gamma);
		for (int j = 0; j < MINBLOCKLEN; j++)
			pbuf[i + j] ^= gamma[j];
		if (!++pcnt[0])
			pcnt[1]++;
	}
}