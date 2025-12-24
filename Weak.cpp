#include "../Qalqan.h"
#include <memory.h>

void encrypt_short(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res, int rounds)
{
    uint8_t block[MAXBLOCKLEN] = { 0 }, block2[MAXBLOCKLEN] = { 0 };
    AddRk(data, rkey, 0, blen, block);
    sBox(block, block2, blen);
    linOp(block2, block, blen);
    for (int i = 1; i < rounds; i++)
    {
        AddRkX(block, rkey, i, blen, block2);
        sBox(block2, block2, blen);
        linOp(block2, block, blen);
    }
    for (int i = 0; i < blen; i++)
        res[i] = block[i];
}

void encrypt_NoK(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res)
{
    uint8_t block[MAXBLOCKLEN] = { 0 }, block2[MAXBLOCKLEN] = { 0 };
    memcpy(block, data, blen);
    sBox(block, block2, blen);
    linOp(block2, block, blen);
    for (int i = 1; i < RNDS(klen) - 1; i++)
    {
        memcpy(block2, block, blen);
        sBox(block2, block2, blen);
        linOp(block2, block, blen);
    }
    memcpy(res, block, blen);
}

void encrypt_NoS(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res)
{
    uint8_t block[MAXBLOCKLEN] = { 0 }, block2[MAXBLOCKLEN] = { 0 };
    AddRk(data, rkey, 0, blen, block);
    memcpy(block2, block, blen);
    linOp(block2, block, blen);
    for (int i = 1; i < RNDS(klen) - 1; i++)
    {
        AddRkX(block, rkey, i, blen, block2);
        linOp(block2, block, blen);
    }
    AddRk(block, rkey, RNDS(klen) - 1, blen, res);
}

void encrypt_NoL(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res)
{
    uint8_t block[MAXBLOCKLEN] = { 0 }, block2[MAXBLOCKLEN] = { 0 };
    AddRk(data, rkey, 0, blen, block);
    sBox(block, block2, blen);
    memcpy(block, block2, blen);
    for (int i = 1; i < RNDS(klen) - 1; i++)
    {
        AddRkX(block, rkey, i, blen, block2);
        sBox(block2, block2, blen);
        memcpy(block, block2, blen);
    }
    AddRk(block, rkey, RNDS(klen) - 1, blen, res);
}

void NoK(void* buf, void* IV, void* key, size_t len)
{
    uint8_t cnt[MINBLOCKLEN] = { 0 }, gamma[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
    uint8_t* pbuf = (uint8_t*)buf;
    uint32_t* pcnt = (uint32_t*)cnt;
    Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
    memcpy(cnt, IV, MINBLOCKLEN);
    for (size_t i = 0; i < len; i += MINBLOCKLEN)
    {
        encrypt_NoK(cnt, rkey, MINKEYLEN, MINBLOCKLEN, gamma);
        for (int j = 0; j < MINBLOCKLEN; j++)
            pbuf[i + j] ^= gamma[j];
        if (!++pcnt[0])
            pcnt[1]++;
    }
}

void NoS(void* buf, void* IV, void* key, size_t len)
{
    uint8_t cnt[MINBLOCKLEN] = { 0 }, gamma[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
    uint8_t* pbuf = (uint8_t*)buf;
    uint32_t* pcnt = (uint32_t*)cnt;
    Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
    memcpy(cnt, IV, MINBLOCKLEN);
    for (size_t i = 0; i < len; i += MINBLOCKLEN)
    {
        encrypt_NoS(cnt, rkey, MINKEYLEN, MINBLOCKLEN, gamma);
        for (int j = 0; j < MINBLOCKLEN; j++)
            pbuf[i + j] ^= gamma[j];
        if (!++pcnt[0])
            pcnt[1]++;
    }
}

void NoL(void* buf, void* IV, void* key, size_t len)
{
    uint8_t cnt[MINBLOCKLEN] = { 0 }, gamma[MINBLOCKLEN] = { 0 }, rkey[MINBLOCKLEN * RNDS(MINKEYLEN)] = { 0 };
    uint8_t* pbuf = (uint8_t*)buf;
    uint32_t* pcnt = (uint32_t*)cnt;
    Kexp((uint8_t*)key, MINKEYLEN, MINBLOCKLEN, rkey);
    memcpy(cnt, IV, MINBLOCKLEN);
    for (size_t i = 0; i < len; i += MINBLOCKLEN)
    {
        encrypt_NoL(cnt, rkey, MINKEYLEN, MINBLOCKLEN, gamma);
        for (int j = 0; j < MINBLOCKLEN; j++)
            pbuf[i + j] ^= gamma[j];
        if (!++pcnt[0])
            pcnt[1]++;
    }
}