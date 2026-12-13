/* Copyright Massachusetts Institute of Technology 1990,1991 */

/*						*/
/*						*/
/*		IMPLEMENTATION OF		*/
/*			hash_int		*/
/*						*/

/*
 * hash_int(i, size): a hash value of the integer i in 0 .. |size| - 1 (0 if
 * size is 0): the remainder of i divided by |size|, with i taken as an
 * unsigned number of the width of an int.
 */

#include "pclu_err.h"
#include "pclu_sys.h"

errcode
hash_int(CLUREF i, CLUREF j, CLUREF *ans)
{
    unsigned long m;

    if (j.num == 0) {
	ans->num = 0;
	signal(ERR_ok);
    }
    m = j.num < 0 ? 0UL - (unsigned long)j.num : (unsigned long)j.num;
    ans->num = (long)((unsigned long)i.num % m);
    signal(ERR_ok);
}
