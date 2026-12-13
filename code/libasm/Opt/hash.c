/* Copyright Massachusetts Institute of Technology 1990,1991 */

/*						*/
/*						*/
/*		IMPLEMENTATION OF		*/
/*			hash			*/
/*						*/

/*
 * hash(s, size): a hash value of the string s in 0 .. |size| - 1 (0 if size
 * is 0).
 *
 * The characters are taken as signed bytes and added up in pairs, in 32-bit
 * two's complement arithmetic: the first character of each pair shifted left
 * by 16 bits, the second one as it is (0 past the end of a string of odd
 * length).  The result is the absolute value of the sum modulo |size|.  The
 * sum, and so the result, is the same for a 32-bit and a 64-bit int.
 */

#include "pclu_err.h"
#include "pclu_sys.h"

errcode
hash(CLUREF s, CLUREF i, CLUREF *ans)
{
    long size = s.str->size;
    unsigned int sum = 0;
    unsigned long a, m;
    long j;

    for (j = 0; j < size; j += 2) {
	sum += (unsigned int)(int)(signed char)s.str->data[j] << 16;
	if (j + 1 < size)
	    sum += (unsigned int)(int)(signed char)s.str->data[j + 1];
    }
    if (i.num == 0) {
	ans->num = 0;
	signal(ERR_ok);
    }
    /* |sum| and |size| as unsigned numbers, also for the most negative value */
    a = (sum & 0x80000000U) ? (unsigned long)(0U - sum) : (unsigned long)sum;
    m = i.num < 0 ? 0UL - (unsigned long)i.num : (unsigned long)i.num;
    ans->num = (long)(a % m);
    signal(ERR_ok);
}
