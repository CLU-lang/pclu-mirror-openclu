/*
 * The real functions sqrt, exp, sin, cos and tan (lib/etc.spc, lib/clu/cos.clu,
 * lib/clu/tan.clu).
 *
 * PCLU declared sqrt, exp and sin but did not implement them: the calls linked
 * to the C library functions of the same name, which take and return a double,
 * so sqrt(2.0) returned 6.062385e+13 and exp failed. cos and tan were written in
 * CLU on top of sin.
 *
 * Here each function computes its result in extended precision and rounds it to
 * the single-precision real. The C names are those the compiler emits for the
 * CLU routines, so this file must not include <math.h>; it uses the long double
 * functions of the C library, which have other names.
 */

#include "pclu_err.h"
#include "pclu_sys.h"

extern long double sqrtl(long double);
extern long double expl(long double);
extern long double sinl(long double);
extern long double cosl(long double);
extern long double tanl(long double);

static void set_real(CLUREF *ans, float v)
{
	ans->num = 0;
	ans->real = v;
}

static int is_infinite(float v)
{
	return v == v && v - v != v - v;
}

/* sqrt = proc (x: real) returns (real) signals (complex_result) */
errcode sqrt(CLUREF x, CLUREF *ans)
{
	if (x.real < 0)
		signal(ERR_complex_result);
	set_real(ans, (float) sqrtl((long double) x.real));
	signal(ERR_ok);
}

/* exp = proc (x: real) returns (real) signals (overflow, underflow) */
errcode exp(CLUREF x, CLUREF *ans)
{
	float v = (float) expl((long double) x.real);
	if (is_infinite(v))
		signal(ERR_overflow);
	if (v == 0 && !is_infinite(x.real))
		signal(ERR_underflow);
	set_real(ans, v);
	signal(ERR_ok);
}

/* sin = proc (x: real) returns (real) */
errcode sin(CLUREF x, CLUREF *ans)
{
	set_real(ans, (float) sinl((long double) x.real));
	signal(ERR_ok);
}

/* cos = proc (x: real) returns (real) */
errcode cos(CLUREF x, CLUREF *ans)
{
	set_real(ans, (float) cosl((long double) x.real));
	signal(ERR_ok);
}

/* tan = proc (x: real) returns (real) signals (overflow, underflow) */
errcode tan(CLUREF x, CLUREF *ans)
{
	float v = (float) tanl((long double) x.real);
	if (is_infinite(v))
		signal(ERR_overflow);
	set_real(ans, v);
	signal(ERR_ok);
}
