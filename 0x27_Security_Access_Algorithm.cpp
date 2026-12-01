// ============================================================================
//  Ford CAN Generic Diagnostic Spec v2003 — KeyGenMkI (EEC-V / FG Falcon / JLR)
//  24-bit seed → 24-bit key via a pair of 32-round LFSR-like mixing loops.
//  Keyed with 5 secret bytes (module-specific — the master side supplies them).
// ============================================================================
//
//  Signature:
//    in  : 3-byte seed
//    in  : 5 key bytes (int[] in the managed API)
//    out : 3-byte key buffer (caller-allocated)
//    returns 0 on success.
//
//  Mirrors FordSecurityAlgorithm.KeyGenMkI() bit-for-bit.
#pragma optimize("", off)
extern "C" __declspec(dllexport) int __stdcall tps_ford_ggds_mki(
    const unsigned char* seed, int seedLen,
    const int* keyBytes,       int keyLen,
    unsigned char* out,        int outCap)
{
    if (!seed || seedLen < 3 || !keyBytes || keyLen < 5 || !out || outCap < 3) return 1;

    int sknum  = keyBytes[0];
    int sknum2 = keyBytes[1];
    int sknum3 = keyBytes[2];
    int sknum4 = keyBytes[3];
    int sknum5 = keyBytes[4];

    int s = (seed[0] << 16) | (seed[1] << 8) | seed[2];

    int sknum13 = (int)((unsigned char)((s >> 0x10) & 0xFF));
    unsigned char b2 = (unsigned char)((s >> 8) & 0xFF);
    unsigned char b3 = (unsigned char)(s & 0xFF);
    int sknum6 = (sknum13 << 0x10) + ((int)b2 << 8) + (int)b3;
    int sknum7 = (sknum6 & 0xFF0000) >> 0x10
               | (sknum6 & 0xFF00)
               | (sknum  << 0x18)
               | (sknum6 & 0xFF) << 0x10;
    int sknum8 = 0xC541A9;

    for (int i = 0; i < 0x20; i++)
    {
        int sknum10;
        int sknum9;
        sknum8 = (((sknum9 = (sknum10 = (((sknum7 >> i & 1) ^ (sknum8 & 1)) << 0x17 | (int)((unsigned)sknum8 >> 1))))
                    & 0xEF6FD7)
                  | ((sknum9 & 0x100000) >> 0x14 ^ (sknum10 & 0x800000) >> 0x17) << 0x14
                  | (((int)((unsigned)sknum8 >> 1) & 0x8000) >> 0xF ^ (sknum10 & 0x800000) >> 0x17) << 0xF
                  | (((int)((unsigned)sknum8 >> 1) & 0x1000) >> 0xC ^ (sknum10 & 0x800000) >> 0x17) << 0xC
                  | 0x20 * (((int)((unsigned)sknum8 >> 1) & 0x20) >> 5 ^ (sknum10 & 0x800000) >> 0x17)
                  | 8    * (((int)((unsigned)sknum8 >> 1) & 8)    >> 3 ^ (sknum10 & 0x800000) >> 0x17));
    }

    int sk = (sknum5 << 0x18) | (sknum4 << 0x10) | sknum2 | (sknum3 << 8);
    for (int j = 0; j < 0x20; j++)
    {
        int sknum12;
        int sknum11;
        sknum8 = (((sknum11 = (sknum12 = (((sk >> j & 1) ^ (sknum8 & 1)) << 0x17 | (int)((unsigned)sknum8 >> 1))))
                    & 0xEF6FD7)
                  | ((sknum11 & 0x100000) >> 0x14 ^ (sknum12 & 0x800000) >> 0x17) << 0x14
                  | (((int)((unsigned)sknum8 >> 1) & 0x8000) >> 0xF ^ (sknum12 & 0x800000) >> 0x17) << 0xF
                  | (((int)((unsigned)sknum8 >> 1) & 0x1000) >> 0xC ^ (sknum12 & 0x800000) >> 0x17) << 0xC
                  | 0x20 * (((int)((unsigned)sknum8 >> 1) & 0x20) >> 5 ^ (sknum12 & 0x800000) >> 0x17)
                  | 8    * (((int)((unsigned)sknum8 >> 1) & 8)    >> 3 ^ (sknum12 & 0x800000) >> 0x17));
    }

    int result = (sknum8 & 0xF0000) >> 0x10
               | 0x10 * (sknum8 & 0xF)
               | ((sknum8 & 0xF00000) >> 0x14 | (sknum8 & 0xF000) >> 8) << 8
               | (sknum8 & 0xFF0) >> 4 << 0x10;

    out[0] = (unsigned char)((result >> 16) & 0xFF);
    out[1] = (unsigned char)((result >>  8) & 0xFF);
    out[2] = (unsigned char)( result        & 0xFF);
    return 0;
}
#pragma optimize("", on)
