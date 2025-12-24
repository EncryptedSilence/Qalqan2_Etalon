#pragma once

#include <cstdint>
#include <stdio.h>
#include <assert.h>

#define SHIFT 17
#define MINBLOCKLEN 16
#define MAXBLOCKLEN 64
#define MINKEYLEN 32
#define MAXKEYLEN 128
#define KEYLENSTEP 16
#define RNDS(x) (16+(x-32)/16)
#define ROTL(x,s) ((x<<s)|(x>>(32-s)))
#define ROTL64(x,s) ((x<<s)|(x>>(64-s))) 

// Key expansion
void Kexp(uint8_t* key, int klen, int blen, uint8_t* rkey);

// Encrypting
void linOp(void* d, void* r, int blocklen);
void sBox(uint8_t* data, uint8_t* res, int blocklen);
void AddRkX(uint8_t* block, uint8_t* rkey, int nr, int blen, uint8_t* res);
void AddRk(uint8_t* block, uint8_t* rkey, int nr, int blen, uint8_t* res);
void encrypt(uint8_t* data, uint8_t*rkey, int klen, int blen, uint8_t* res);

// Decrypting
void InvAddRk(uint8_t* block, uint8_t* rkey, int nr, int blen, uint8_t* res);
void InvlinOp(void* d, void* r, int blocklen);
void InvsBox(uint8_t* data, uint8_t* res, int blocklen);
void decrypt(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res);

// PRNG
void init(uint32_t ix);
uint8_t rnext();	// (1103515245 * x + 12345 mod 2**32)[23..16]

// Tests
bool testAddRk();
bool testInvAddRk();
bool testInvSbox();
bool testInvLinOp();
bool testEncDec();
bool testEtalon();

// Speed tests
double SpeedTestKexp(void f(uint8_t*, int, int, uint8_t*), int klen, int blen);
double SpeedTestEnc(void f(uint8_t*, uint8_t*, int, int, uint8_t*), int klen, int blen);

// Avalanche test
void avalanche();

// Test vectors generators
void KexpV(uint8_t* key, int klen, int blen, uint8_t* rkey, FILE* f);
void KexpVV(uint8_t* key, int klen, int blen, uint8_t* rkey, FILE* f);
void ETestVectors(FILE* f);
void encryptV(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res, FILE* f);
void ShortTestVectors(FILE* f);

// Modes of operation
void CFB(void* buf, void* IV, void* key, size_t len);
void CBC(void* buf, void* IV, void* key, size_t len);
void CTR(void* buf, void* IV, void* key, size_t len);
void OFB(void* buf, void* IV, void* key, size_t len);

// Weakened versions of Qalqan
void encrypt_short(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res, int rounds);
void encrypt_NoK(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res);
void encrypt_NoS(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res);
void encrypt_NoL(uint8_t* data, uint8_t* rkey, int klen, int blen, uint8_t* res);
void NoK(void* buf, void* IV, void* key, size_t len);
void NoS(void* buf, void* IV, void* key, size_t len);
void NoL(void* buf, void* IV, void* key, size_t len);

// Generate ciphertext for satistical tests
int GenCText(const char* fname, void mode(void* buf, void* IV, void* key, size_t len));
void GenStatFiles();