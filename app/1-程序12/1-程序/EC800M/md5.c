// /*
//  * Simple MD5 implementation
//  *
//  * Compile with: gcc -o md5 md5.c
//  */
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <stdint.h>
 
// // Constants are the integer part of the sines of integers (in radians) * 2^32.
// const uint32_t k[64] = {
// 0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee ,
// 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501 ,
// 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be ,
// 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821 ,
// 0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa ,
// 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8 ,
// 0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed ,
// 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a ,
// 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c ,
// 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70 ,
// 0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05 ,
// 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665 ,
// 0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039 ,
// 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1 ,
// 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1 ,
// 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391 };
 
// // r specifies the per-round shift amounts
// const uint32_t r[] = {7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
//                       5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
//                       4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
//                       6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};
 
// // leftrotate function definition
// #define LEFTROTATE(x, c) (((x) << (c)) | ((x) >> (32 - (c))))
 
// void to_bytes(uint32_t val, uint8_t *bytes)
// {
//     bytes[0] = (uint8_t) val;
//     bytes[1] = (uint8_t) (val >> 8);
//     bytes[2] = (uint8_t) (val >> 16);
//     bytes[3] = (uint8_t) (val >> 24);
// }
 
// uint32_t to_int32(const uint8_t *bytes)
// {
//     return (uint32_t) bytes[0]
//         | ((uint32_t) bytes[1] << 8)
//         | ((uint32_t) bytes[2] << 16)
//         | ((uint32_t) bytes[3] << 24);
// }
 
// void md5(const uint8_t *initial_msg, size_t initial_len, uint8_t *digest) {
 
//     // These vars will contain the hash
//     uint32_t h0, h1, h2, h3;
 
//     // Message (to prepare)
//     uint8_t *msg = NULL;
 
//     size_t new_len, offset;
//     uint32_t w[16];
//     uint32_t a, b, c, d, i, f, g, temp;
 
//     // Initialize variables - simple count in nibbles:
//     h0 = 0x67452301;
//     h1 = 0xefcdab89;
//     h2 = 0x98badcfe;
//     h3 = 0x10325476;
 
//     //Pre-processing:
//     //append "1" bit to message    
//     //append "0" bits until message length in bits ≡ 448 (mod 512)
//     //append length mod (2^64) to message
 
//     for (new_len = initial_len + 1; new_len % (512/8) != 448/8; new_len++)
//         ;
 
//     msg = (uint8_t*)malloc(new_len + 8);
//     memcpy(msg, initial_msg, initial_len);
//     msg[initial_len] = 0x80; // append the "1" bit; most significant bit is "first"
//     for (offset = initial_len + 1; offset < new_len; offset++)
//         msg[offset] = 0; // append "0" bits
 
//     // append the len in bits at the end of the buffer.
//     to_bytes(initial_len*8, msg + new_len);
//     // initial_len>>29 == initial_len*8>>32, but avoids overflow.
//     to_bytes(initial_len>>29, msg + new_len + 4);
 
//     // Process the message in successive 512-bit chunks:
//     //for each 512-bit chunk of message:
//     for(offset=0; offset<new_len; offset += (512/8)) {
 
//         // break chunk into sixteen 32-bit words w[j], 0 ≤ j ≤ 15
//         for (i = 0; i < 16; i++)
//             w[i] = to_int32(msg + offset + i*4);
 
//         // Initialize hash value for this chunk:
//         a = h0;
//         b = h1;
//         c = h2;
//         d = h3;
 
//         // Main loop:
//         for(i = 0; i<64; i++) {
 
//             if (i < 16) {
//                 f = (b & c) | ((~b) & d);
//                 g = i;
//             } else if (i < 32) {
//                 f = (d & b) | ((~d) & c);
//                 g = (5*i + 1) % 16;
//             } else if (i < 48) {
//                 f = b ^ c ^ d;
//                 g = (3*i + 5) % 16;          
//             } else {
//                 f = c ^ (b | (~d));
//                 g = (7*i) % 16;
//             }
 
//             temp = d;
//             d = c;
//             c = b;
//             b = b + LEFTROTATE((a + f + k[i] + w[g]), r[i]);
//             a = temp;
 
//         }
 
//         // Add this chunk's hash to result so far:
//         h0 += a;
//         h1 += b;
//         h2 += c;
//         h3 += d;
 
//     }
 
//     // cleanup
//     free(msg);
 
//     //var char digest[16] := h0 append h1 append h2 append h3 //(Output is in little-endian)
//     to_bytes(h0, digest);
//     to_bytes(h1, digest + 4);
//     to_bytes(h2, digest + 8);
//     to_bytes(h3, digest + 12);
// }


// //MD5 of 'Hello, World!': 65a8e27d8879283831b664bd8b7f0ad4
// int md5_test() {
//     const char *msg = "Hello, World!";
//     size_t len = strlen(msg);
//     uint8_t result[16];

//     // 计算MD5
//     md5((uint8_t *)msg, len, result);

//     // 显示结果
//     printf("MD5 of '%s': ", msg);
//     for (int i = 0; i < 16; i++) {
//         printf("%02x", result[i]);
//     }
//     puts("");

//     return 0;
// }

/*
 **********************************************************************
 ** md5.c                                                            **
 ** RSA Data Security, Inc. MD5 Message Digest Algorithm             **
 ** Created: 2/17/90 RLR                                             **
 ** Revised: 1/91 SRD,AJ,BSK,JT Reference C Version                  **
 **********************************************************************
 */

/*
 **********************************************************************
 ** Copyright (C) 1990, RSA Data Security, Inc. All rights reserved. **
 **                                                                  **
 ** License to copy and use this software is granted provided that   **
 ** it is identified as the "RSA Data Security, Inc. MD5 Message     **
 ** Digest Algorithm" in all material mentioning or referencing this **
 ** software or this function.                                       **
 **                                                                  **
 ** License is also granted to make and use derivative works         **
 ** provided that such works are identified as "derived from the RSA **
 ** Data Security, Inc. MD5 Message Digest Algorithm" in all         **
 ** material mentioning or referencing the derived work.             **
 **                                                                  **
 ** RSA Data Security, Inc. makes no representations concerning      **
 ** either the merchantability of this software or the suitability   **
 ** of this software for any particular purpose.  It is provided "as **
 ** is" without express or implied warranty of any kind.             **
 **                                                                  **
 ** These notices must be retained in any copies of any part of this **
 ** documentation and/or software.                                   **
 **********************************************************************
 */

/* -- include the following line if the md5.h header file is separate -- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "md5.h"

/* forward declaration */

static unsigned char PADDING[64] = {
  0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* F, G and H are basic MD5 functions: selection, majority, parity */
#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))

/* ROTATE_LEFT rotates x left n bits */
#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32-(n))))

/* FF, GG, HH, and II transformations for rounds 1, 2, 3, and 4 */
/* Rotation is separate from addition to prevent recomputation */
#define FF(a, b, c, d, x, s, ac) \
  {(a) += F ((b), (c), (d)) + (x) + (UINT4)(ac); \
   (a) = ROTATE_LEFT ((a), (s)); \
   (a) += (b); \
  }
#define GG(a, b, c, d, x, s, ac) \
  {(a) += G ((b), (c), (d)) + (x) + (UINT4)(ac); \
   (a) = ROTATE_LEFT ((a), (s)); \
   (a) += (b); \
  }
#define HH(a, b, c, d, x, s, ac) \
  {(a) += H ((b), (c), (d)) + (x) + (UINT4)(ac); \
   (a) = ROTATE_LEFT ((a), (s)); \
   (a) += (b); \
  }
#define II(a, b, c, d, x, s, ac) \
  {(a) += I ((b), (c), (d)) + (x) + (UINT4)(ac); \
   (a) = ROTATE_LEFT ((a), (s)); \
   (a) += (b); \
  }


/* Basic MD5 step. Transform buf based on in.
 */
static void Transform (unsigned long int *buf, unsigned long int *in)
{
	unsigned long int a = buf[0], b = buf[1], c = buf[2], d = buf[3];

  /* Round 1 */
#define S11 7
#define S12 12
#define S13 17
#define S14 22
	FF(a, b, c, d, in[0], S11, 3614090360); /* 1 */
	FF(d, a, b, c, in[1], S12, 3905402710); /* 2 */
	FF(c, d, a, b, in[2], S13, 606105819); /* 3 */
	FF(b, c, d, a, in[3], S14, 3250441966); /* 4 */
	FF(a, b, c, d, in[4], S11, 4118548399); /* 5 */
	FF(d, a, b, c, in[5], S12, 1200080426); /* 6 */
	FF(c, d, a, b, in[6], S13, 2821735955); /* 7 */
	FF(b, c, d, a, in[7], S14, 4249261313); /* 8 */
	FF(a, b, c, d, in[8], S11, 1770035416); /* 9 */
	FF(d, a, b, c, in[9], S12, 2336552879); /* 10 */
	FF(c, d, a, b, in[10], S13, 4294925233); /* 11 */
	FF(b, c, d, a, in[11], S14, 2304563134); /* 12 */
	FF(a, b, c, d, in[12], S11, 1804603682); /* 13 */
	FF(d, a, b, c, in[13], S12, 4254626195); /* 14 */
	FF(c, d, a, b, in[14], S13, 2792965006); /* 15 */
	FF(b, c, d, a, in[15], S14, 1236535329); /* 16 */

  /* Round 2 */
#define S21 5
#define S22 9
#define S23 14
#define S24 20
	GG(a, b, c, d, in[1], S21, 4129170786); /* 17 */
	GG(d, a, b, c, in[6], S22, 3225465664); /* 18 */
	GG(c, d, a, b, in[11], S23, 643717713); /* 19 */
	GG(b, c, d, a, in[0], S24, 3921069994); /* 20 */
	GG(a, b, c, d, in[5], S21, 3593408605); /* 21 */
	GG(d, a, b, c, in[10], S22, 38016083); /* 22 */
	GG(c, d, a, b, in[15], S23, 3634488961); /* 23 */
	GG(b, c, d, a, in[4], S24, 3889429448); /* 24 */
	GG(a, b, c, d, in[9], S21, 568446438); /* 25 */
	GG(d, a, b, c, in[14], S22, 3275163606); /* 26 */
	GG(c, d, a, b, in[3], S23, 4107603335); /* 27 */
	GG(b, c, d, a, in[8], S24, 1163531501); /* 28 */
	GG(a, b, c, d, in[13], S21, 2850285829); /* 29 */
	GG(d, a, b, c, in[2], S22, 4243563512); /* 30 */
	GG(c, d, a, b, in[7], S23, 1735328473); /* 31 */
	GG(b, c, d, a, in[12], S24, 2368359562); /* 32 */

  /* Round 3 */
#define S31 4
#define S32 11
#define S33 16
#define S34 23
	HH(a, b, c, d, in[5], S31, 4294588738); /* 33 */
	HH(d, a, b, c, in[8], S32, 2272392833); /* 34 */
	HH(c, d, a, b, in[11], S33, 1839030562); /* 35 */
	HH(b, c, d, a, in[14], S34, 4259657740); /* 36 */
	HH(a, b, c, d, in[1], S31, 2763975236); /* 37 */
	HH(d, a, b, c, in[4], S32, 1272893353); /* 38 */
	HH(c, d, a, b, in[7], S33, 4139469664); /* 39 */
	HH(b, c, d, a, in[10], S34, 3200236656); /* 40 */
	HH(a, b, c, d, in[13], S31, 681279174); /* 41 */
	HH(d, a, b, c, in[0], S32, 3936430074); /* 42 */
	HH(c, d, a, b, in[3], S33, 3572445317); /* 43 */
	HH(b, c, d, a, in[6], S34, 76029189); /* 44 */
	HH(a, b, c, d, in[9], S31, 3654602809); /* 45 */
	HH(d, a, b, c, in[12], S32, 3873151461); /* 46 */
	HH(c, d, a, b, in[15], S33, 530742520); /* 47 */
	HH(b, c, d, a, in[2], S34, 3299628645); /* 48 */

  /* Round 4 */
#define S41 6
#define S42 10
#define S43 15
#define S44 21
	II(a, b, c, d, in[0], S41, 4096336452); /* 49 */
	II(d, a, b, c, in[7], S42, 1126891415); /* 50 */
	II(c, d, a, b, in[14], S43, 2878612391); /* 51 */
	II(b, c, d, a, in[5], S44, 4237533241); /* 52 */
	II(a, b, c, d, in[12], S41, 1700485571); /* 53 */
	II(d, a, b, c, in[3], S42, 2399980690); /* 54 */
	II(c, d, a, b, in[10], S43, 4293915773); /* 55 */
	II(b, c, d, a, in[1], S44, 2240044497); /* 56 */
	II(a, b, c, d, in[8], S41, 1873313359); /* 57 */
	II(d, a, b, c, in[15], S42, 4264355552); /* 58 */
	II(c, d, a, b, in[6], S43, 2734768916); /* 59 */
	II(b, c, d, a, in[13], S44, 1309151649); /* 60 */
	II(a, b, c, d, in[4], S41, 4149444226); /* 61 */
	II(d, a, b, c, in[11], S42, 3174756917); /* 62 */
	II(c, d, a, b, in[2], S43, 718787259); /* 63 */
	II(b, c, d, a, in[9], S44, 3951481745); /* 64 */

	buf[0] += a;
	buf[1] += b;
	buf[2] += c;
	buf[3] += d;
}



void MD5Init(MD5_CTX *mdContext) {
	mdContext->i[0] = mdContext->i[1] = (UINT4) 0;

	/* Load magic initialization constants.
	 */
	mdContext->buf[0] = (UINT4) 0x67452301;
	mdContext->buf[1] = (UINT4) 0xefcdab89;
	mdContext->buf[2] = (UINT4) 0x98badcfe;
	mdContext->buf[3] = (UINT4) 0x10325476;
}

void MD5Update(MD5_CTX *mdContext, unsigned char *inBuf, unsigned int inLen) {
	UINT4 in[16];
	int mdi;
	unsigned int i, ii;

	/* compute number of bytes mod 64 */
	mdi = (int) ((mdContext->i[0] >> 3) & 0x3F);

	/* update number of bits */
	if ((mdContext->i[0] + ((UINT4) inLen << 3)) < mdContext->i[0])
		mdContext->i[1]++;
	mdContext->i[0] += ((UINT4) inLen << 3);
	mdContext->i[1] += ((UINT4) inLen >> 29);

	while (inLen--) {
		/* add new character to buffer, increment mdi */
		mdContext->in[mdi++] = *inBuf++;

		/* transform if necessary */
		if (mdi == 0x40) {
			for (i = 0, ii = 0; i < 16; i++, ii += 4)
				in[i] = (((UINT4) mdContext->in[ii + 3]) << 24) | (((UINT4) mdContext->in[ii + 2]) << 16) | (((UINT4) mdContext->in[ii + 1]) << 8) | ((UINT4) mdContext->in[ii]);
			Transform(mdContext->buf, in);
			mdi = 0;
		}
	}
}

void MD5Final(MD5_CTX *mdContext) {
	UINT4 in[16];
	int mdi;
	unsigned int i, ii;
	unsigned int padLen;

	/* save number of bits */
	in[14] = mdContext->i[0];
	in[15] = mdContext->i[1];

	/* compute number of bytes mod 64 */
	mdi = (int) ((mdContext->i[0] >> 3) & 0x3F);

	/* pad out to 56 mod 64 */
	padLen = (mdi < 56) ? (56 - mdi) : (120 - mdi);
	MD5Update(mdContext, PADDING, padLen);

	/* append length in bits and transform */
	for (i = 0, ii = 0; i < 14; i++, ii += 4)
		in[i] = (((UINT4) mdContext->in[ii + 3]) << 24) | (((UINT4) mdContext->in[ii + 2]) << 16) | (((UINT4) mdContext->in[ii + 1]) << 8) | ((UINT4) mdContext->in[ii]);
	Transform(mdContext->buf, in);

	/* store buffer in digest */
	for (i = 0, ii = 0; i < 4; i++, ii += 4) {
		mdContext->digest[ii] = (unsigned char) (mdContext->buf[i] & 0xFF);
		mdContext->digest[ii + 1] = (unsigned char) ((mdContext->buf[i] >> 8) & 0xFF);
		mdContext->digest[ii + 2] = (unsigned char) ((mdContext->buf[i] >> 16) & 0xFF);
		mdContext->digest[ii + 3] = (unsigned char) ((mdContext->buf[i] >> 24) & 0xFF);
	}
}

extern int port_num;
void md5_test()
{
    MD5_CTX     mdCtx;
    char  data[]="hello world";

    MD5Init(&mdCtx);
    
   MD5Update(&mdCtx, data, strlen(data));
    
    MD5Final(&mdCtx);
    // 显示结果
    port_num=1;
    printf("MD5 result: ");
    for (int i = 0; i < 16; i++) {
        printf("%02x", mdCtx.digest[i]);
    }
}




