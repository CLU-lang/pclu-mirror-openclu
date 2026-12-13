/* Copyright Massachusetts Institute of Technology 1990,1991 */

/*						*/
/*						*/
/*		IMPLEMENTATION OF		*/
/*			mint			*/
/*						*/

/*
 * Bit operations on integers.
 *
 * An int is a long of INT_BITS bits (32 or 64) in two's complement.  Bits are
 * numbered from 0 (least significant) to INT_BITS - 1 (the sign bit).  All
 * operations work on the full width of an int and compute on unsigned long,
 * so that none of them depends on undefined behavior of C.
 *
 * i_and, i_or, i_xor, i_not   bitwise operations
 * i_shift(i, cnt)             cnt >= 0: i * 2^cnt, overflow if the result is
 *                             not an int; cnt < 0: i / 2^-cnt rounded toward
 *                             negative infinity (0 or -1 for -cnt >= INT_BITS)
 * i_rotate(i, cnt)            the bits of i rotated left by cnt mod INT_BITS
 *                             (right for negative cnt)
 * i_get(i, start, cnt)        the field of cnt bits whose highest bit is bit
 *                             start, that is bits start-cnt+1 .. start,
 *                             shifted to bit 0 and padded with zeros
 * i_set(i, start, cnt, val)   i with that field replaced by the low cnt bits
 *                             of val; the other bits of val are ignored
 *                             (for both: illegal_size if cnt <= 0, bounds if
 *                             start is not a bit number or cnt > start + 1)
 * i_get1(i, bit)              whether bit number bit of i is 1
 * i_set1(i, bit, b)           i with bit number bit set to b
 *                             (for both: bounds if bit is not a bit number)
 * i_first1(i)                 number of the highest 1 bit (INT_BITS - 1 for
 *                             a negative i); none if i = 0
 * i_last1(i)                  number of the lowest 1 bit; none if i = 0
 *
 * The signal overflow is in the specifications of most of these operations,
 * but only i_shift signals it.
 */

#include <limits.h>
#include "pclu_err.h"
#include "pclu_sys.h"

#define INT_BITS ((long)(CHAR_BIT * sizeof(long)))

/* The low n bits set, 1 <= n <= INT_BITS. */
static unsigned long
low_bits(long n)
{
    return n >= INT_BITS ? ~0UL : (1UL << n) - 1;
}

errcode
i_and(CLUREF i, CLUREF j, CLUREF *ans)
{
    ans->num = i.num & j.num;
    signal(ERR_ok);
}

errcode
i_or(CLUREF i, CLUREF j, CLUREF *ans)
{
    ans->num = i.num | j.num;
    signal(ERR_ok);
}

errcode
i_xor(CLUREF i, CLUREF j, CLUREF *ans)
{
    ans->num = i.num ^ j.num;
    signal(ERR_ok);
}

errcode
i_not(CLUREF i, CLUREF *ans)
{
    ans->num = ~i.num;
    signal(ERR_ok);
}

errcode
i_shift(CLUREF i, CLUREF cnt, CLUREF *ans)
{
    long x = i.num;
    long n = cnt.num;
    long r;

    if (n >= 0) {
	if (x == 0) {
	    ans->num = 0;
	    signal(ERR_ok);
	}
	if (n >= INT_BITS) {
	    signal(ERR_overflow);
	}
	r = (long)((unsigned long)x << n);
	/* no bit, including the sign, may be lost */
	if ((r >> n) != x) {
	    signal(ERR_overflow);
	}
	ans->num = r;
	signal(ERR_ok);
    }
    /* >> on a negative long is an arithmetic shift with gcc and clang */
    if (n <= -INT_BITS)
	ans->num = x < 0 ? -1 : 0;
    else
	ans->num = x >> -n;
    signal(ERR_ok);
}

errcode
i_rotate(CLUREF i, CLUREF cnt, CLUREF *ans)
{
    unsigned long u = (unsigned long)i.num;
    long k = cnt.num % INT_BITS;

    if (k < 0)
	k += INT_BITS;
    if (k != 0)
	u = (u << k) | (u >> (INT_BITS - k));
    ans->num = (long)u;
    signal(ERR_ok);
}

/* Check the field of cnt bits whose highest bit is start. */
static errcode
check_field(long start, long cnt)
{
    if (cnt <= 0)
	return ERR_illegal_size;
    if (start < 0 || start >= INT_BITS || cnt > start + 1)
	return ERR_bounds;
    return ERR_ok;
}

errcode
i_get(CLUREF i, CLUREF start, CLUREF cnt, CLUREF *ans)
{
    errcode err = check_field(start.num, cnt.num);
    long low;

    if (err != ERR_ok) {
	signal(err);
    }
    low = start.num - cnt.num + 1;
    ans->num = (long)(((unsigned long)i.num >> low) & low_bits(cnt.num));
    signal(ERR_ok);
}

errcode
i_set(CLUREF i, CLUREF start, CLUREF cnt, CLUREF val, CLUREF *ans)
{
    errcode err = check_field(start.num, cnt.num);
    long low;
    unsigned long mask;

    if (err != ERR_ok) {
	signal(err);
    }
    low = start.num - cnt.num + 1;
    mask = low_bits(cnt.num) << low;
    ans->num = (long)(((unsigned long)i.num & ~mask)
		      | (((unsigned long)val.num << low) & mask));
    signal(ERR_ok);
}

errcode
i_get1(CLUREF i, CLUREF bit, CLUREF *ans)
{
    if (bit.num < 0 || bit.num >= INT_BITS) {
	signal(ERR_bounds);
    }
    ans->tf = ((unsigned long)i.num >> bit.num) & 1;
    signal(ERR_ok);
}

errcode
i_set1(CLUREF i, CLUREF bit, CLUREF b, CLUREF *ans)
{
    unsigned long u = (unsigned long)i.num;

    if (bit.num < 0 || bit.num >= INT_BITS) {
	signal(ERR_bounds);
    }
    if (b.tf)
	u |= 1UL << bit.num;
    else
	u &= ~(1UL << bit.num);
    ans->num = (long)u;
    signal(ERR_ok);
}

errcode
i_first1(CLUREF i, CLUREF *ans)
{
    unsigned long u = (unsigned long)i.num;
    long j;

    if (u == 0) {
	signal(ERR_none);
    }
    for (j = INT_BITS - 1; ((u >> j) & 1) == 0; j--)
	;
    ans->num = j;
    signal(ERR_ok);
}

errcode
i_last1(CLUREF i, CLUREF *ans)
{
    unsigned long u = (unsigned long)i.num;
    long j;

    if (u == 0) {
	signal(ERR_none);
    }
    for (j = 0; ((u >> j) & 1) == 0; j++)
	;
    ans->num = j;
    signal(ERR_ok);
}
