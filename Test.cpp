#include "Qalqan.h"

extern uint8_t sb[256];
extern uint8_t isb[256];

bool testAddRk()
{
	int blen_vals[3] = {16, 32, 64};
	uint8_t data[MAXBLOCKLEN] = { 0 }, rkey[MAXBLOCKLEN] = { 0 }, sum[MAXBLOCKLEN] = { 0 }, et[MAXBLOCKLEN] = { 0 };

	for (int blen_ind = 0; blen_ind < 3; blen_ind++)
	{
		int blen = blen_vals[blen_ind];
		for (int i = 0; i < blen; i++)
		{
			data[i] = i;
			rkey[i] = i;
			et[i] = 2 * i;
		}
		AddRk(data, rkey, 0, blen, sum);
		for (int i = 0; i < blen; i++)
		{
			if (sum[i] != et[i])
				return false;
		}

		for (int i = 0; i < blen; i++)
		{
			data[i] = 255 - i;
			rkey[i] = i;
			et[i] = 0;
		}
		rkey[0] = 1;
		AddRk(data, rkey, 0, blen, sum);
		for (int i = 0; i < blen; i++)
		{
			if (sum[i] != et[i])
				return false;
		}
	}
	return true;
}

bool testInvAddRk()
{
	uint8_t data[MAXBLOCKLEN] = {0}, rkey[MAXBLOCKLEN] = {0}, sum[MAXBLOCKLEN] = {0}, dif[MAXBLOCKLEN] = {0};
	int blen_vals[3] = {16, 32, 64};

	for (int blen_ind = 0; blen_ind < 3; blen_ind++)
	{
		int blen = blen_vals[blen_ind];
		for (int i = 0; i < blen; i++)
		{
			data[i] = i;
			rkey[i] = i;
		}
		AddRk(data, rkey, 0, blen, sum);
		InvAddRk(sum, rkey, 0, blen, dif);
		for (int i = 0; i < blen; i++)
			if (dif[i] != data[i])
				return false;

		for (int i = 0; i < blen; i++)
		{
			data[i] = 137 * (i + 1);
			rkey[i] = 195 * (i + 1);
		}
		AddRk(data, rkey, 0, blen, sum);
		InvAddRk(sum, rkey, 0, blen, dif);
		for (int i = 0; i < blen; i++)
			if (dif[i] != data[i])
				return false;
	}

	return true;
}

bool testInvSbox()
{
	uint8_t data[MAXBLOCKLEN] = { 0 }, res[MAXBLOCKLEN] = { 0 }, inv[MAXBLOCKLEN] = { 0 };
	for (int i = 0; i < MAXBLOCKLEN; i++)
		data[i] = 137 * (i + 1);
	for (int i = 0; i < MAXBLOCKLEN; i++)
		res[i] = sb[data[i]];
	for (int i = 0; i < MAXBLOCKLEN; i++)
		inv[i] = isb[res[i]];
	for (int i = 0; i < MAXBLOCKLEN; i++)
		if (inv[i] != data[i])
			return false;

	return true;
}

bool testInvLinOp()
{
	int blen_vals[3] = {16, 32, 64};
	uint8_t data[MAXBLOCKLEN] = { 0 }, res[MAXBLOCKLEN] = { 0 }, inv[MAXBLOCKLEN] = { 0 };
	for (int blen_ind = 0; blen_ind < 3; blen_ind++)
	{
		int blen = blen_vals[blen_ind];
		for (int i = 0; i < blen; i++)
			data[i] = 137 * (i + 1);
		linOp(data, res, blen);
		InvlinOp(res, inv, blen);
		for (int i = 0; i < blen; i++)
			if (inv[i] != data[i])
				return false;
	}

	return true;
}

bool testEncDec()
{
	int blen_vals[3] = {16, 32, 64};
	uint8_t data[MAXBLOCKLEN] = {0}, cipher[MAXBLOCKLEN] = {0}, open[MAXBLOCKLEN] = {0};
	uint8_t rkey[RNDS(MAXKEYLEN) * MAXBLOCKLEN];
	init(0);
	for (int i = 0; i < RNDS(MAXKEYLEN) * MAXBLOCKLEN; i++)
		rkey[i] = rnext();
	for (int klen = MINKEYLEN; klen < MAXKEYLEN; klen += KEYLENSTEP)
	{
		for (int blen_ind = 0; blen_ind < 3; blen_ind++)
		{
			int blen = blen_vals[blen_ind];
			encrypt(data, rkey, klen, blen, cipher);
			decrypt(cipher, rkey, klen, blen, open);
			for (int i = 0; i < blen; i++)
				if (data[i] != open[i])
					return false;
			for (int ex = 0; ex < 1000; ex++)
			{
				for (int i = 0; i < blen; i++)
					data[i] = rnext();
				encrypt(data, rkey, klen, blen, cipher);
				decrypt(cipher, rkey, klen, blen, open);
				for (int i = 0; i < blen; i++)
					if (data[i] != open[i])
						return false;
			}
		}
	}
	return true;
}

bool testEtalon()
{
	int blen_vals[3] = {16, 32, 64};
	uint8_t data[MAXBLOCKLEN] = {0}, cipher[MAXBLOCKLEN] = {0}, cipherV[MAXBLOCKLEN] = {0};
	uint8_t key[MAXKEYLEN], rkey[RNDS(MAXKEYLEN) * MAXBLOCKLEN], rkeyV[RNDS(MAXKEYLEN) * MAXBLOCKLEN];
	init(0);
	for (int i = 0; i < MAXKEYLEN; i++)
		key[i] = rnext();
	FILE* f = fopen("testetalon.txt", "w");
	if(f == NULL)
		return false;
	for (int klen = MINKEYLEN; klen < MAXKEYLEN; klen += KEYLENSTEP)
	{
		for (int blen_ind = 0; blen_ind < 3; blen_ind++)
		{
			int blen = blen_vals[blen_ind];
			for(int i = 0; i < blen; i++)
				data[i] = rnext();
			Kexp(key, klen, blen, rkey);
			fprintf(f, "\n***** Key expansion, key len = %d *****\n", klen*8);
			KexpV(key, klen, blen, rkeyV, f);
			for (int i = 0; i < RNDS(klen) * blen; i++)
				if (rkey[i] != rkeyV[i])
				{
					fclose(f);
					return false;
				}
			encrypt(data, rkey, klen, blen, cipher);
			fprintf(f, "\n***** Encryption, key len = %d, block len = %d *****\n", klen * 8, blen * 8);
			encryptV(data, rkeyV, klen, blen, cipherV, f);
			for (int i = 0; i < blen; i++)
				if (cipher[i] != cipherV[i])
				{
					fclose(f);
					return false;
				}
		}
	}
	fclose(f);
	return true;
}

void GenStatFiles()
{
	GenCText("CFB.bin", CFB);
	GenCText("CBC.bin", CBC);
	GenCText("OFB.bin", OFB);
	GenCText("CTR.bin", CTR);
	GenCText("NoK.bin", NoK);
	GenCText("NoS.bin", NoS);
	GenCText("NoL.bin", NoL);
}