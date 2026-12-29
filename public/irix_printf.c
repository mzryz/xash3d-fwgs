/*
irix_printf.c - C99 snprintf family for SGI IRIX

IRIX's libc predates C99 here: vsnprintf( NULL, 0, ... ) returns -1, text that
was cut off returns the length that fitted rather than the length needed, and
%zu, %td and %hhd aren't known, which also shifts every argument after them.

These definitions are linked into each module and hidden, so calls from inside
the module use them instead of libc's. Only a single floating point value at a
time is handed to libc's sprintf.
*/
#if defined( __sgi ) || defined( IRIX_PRINTF_TEST )
#include <limits.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef IRIX_PRINTF_TEST
	#define vsnprintf irix_vsnprintf
	#define snprintf  irix_snprintf
	#define vasprintf irix_vasprintf
	#define asprintf  irix_asprintf
#endif

#define HIDDEN __attribute__(( visibility( "hidden" )))

HIDDEN int vsnprintf( char *buf, size_t size, const char *fmt, va_list ap );
HIDDEN int snprintf( char *buf, size_t size, const char *fmt, ... );
HIDDEN int vasprintf( char **out, const char *fmt, va_list ap );
HIDDEN int asprintf( char **out, const char *fmt, ... );

#define FL_LEFT  1
#define FL_PLUS  2
#define FL_SPACE 4
#define FL_ALT   8
#define FL_ZERO  16

#define MAX_FLOAT_PREC 340 // together with the 309 digits of DBL_MAX this fits the buffer below

typedef struct
{
	char   *buf;
	size_t size;
	size_t len;
} out_t;

static void Out( out_t *o, const char *s, size_t n )
{
	if( o->len < o->size )
	{
		size_t room = o->size - o->len;
		memcpy( o->buf + o->len, s, n < room ? n : room );
	}
	o->len += n;
}

static void Pad( out_t *o, char c, int n )
{
	while( n-- > 0 )
		Out( o, &c, 1 );
}

// sign or 0x, then zeros, then the digits, padded with blanks to the width
static void Number( out_t *o, const char *prefix, int zeros, const char *digits, int ndigits, int width, int flags )
{
	int nprefix = (int)strlen( prefix );
	int blanks = width - nprefix - zeros - ndigits;

	if( !( flags & FL_LEFT ))
		Pad( o, ' ', blanks );
	Out( o, prefix, nprefix );
	Pad( o, '0', zeros );
	Out( o, digits, ndigits );
	if( flags & FL_LEFT )
		Pad( o, ' ', blanks );
}

static void Integer( out_t *o, unsigned long long v, int negative, char conv, int width, int prec, int flags )
{
	char tmp[32], *p = tmp + sizeof( tmp );
	const char *set = conv == 'X' ? "0123456789ABCDEF" : "0123456789abcdef";
	const char *prefix = "";
	unsigned int base = ( conv == 'x' || conv == 'X' ) ? 16 : conv == 'o' ? 8 : 10;
	int ndigits, zeros = 0;

	if( conv == 'd' )
		prefix = negative ? "-" : ( flags & FL_PLUS ) ? "+" : ( flags & FL_SPACE ) ? " " : "";
	else if( base == 16 && ( flags & FL_ALT ) && v )
		prefix = conv == 'X' ? "0X" : "0x";

	if( v <= ULONG_MAX )
	{
		// 64-bit division is slow on 32-bit targets
		unsigned long l = (unsigned long)v;
		for( ; l; l /= base )
			*--p = set[l % base];
	}
	else
	{
		for( ; v; v /= base )
			*--p = set[v % base];
	}

	ndigits = (int)( tmp + sizeof( tmp ) - p );

	if( prec >= 0 )
		zeros = prec - ndigits;
	else if( ndigits == 0 )
		zeros = 1;

	if( zeros < 0 )
		zeros = 0;

	if( base == 8 && ( flags & FL_ALT ) && zeros == 0 )
		zeros = 1;

	if( prec < 0 && ( flags & FL_ZERO ) && !( flags & FL_LEFT ))
	{
		int fill = width - (int)strlen( prefix ) - ndigits;
		if( fill > zeros )
			zeros = fill;
	}

	Number( o, prefix, zeros, p, ndigits, width, flags );
}

static void Float( out_t *o, double v, char conv, int width, int prec, int flags )
{
	char spec[24], tmp[1024];
	const char *prefix = "", *digits = tmp;
	char *s = spec;
	int n, zeros = 0;
	int upper = conv >= 'A' && conv <= 'Z';

	if( v != v || v - v != 0 )
	{
		// IRIX writes nan0x7fffffff
		if( v != v )
			digits = upper ? "NAN" : "nan";
		else
			digits = upper ? "INF" : "inf";
		n = 3;
		flags &= ~FL_ZERO;
		if( v < 0 )
			prefix = "-";
	}
	else
	{
		if( prec > MAX_FLOAT_PREC )
			prec = MAX_FLOAT_PREC;

		*s++ = '%';
		if( flags & FL_ALT )
			*s++ = '#';
		if( prec >= 0 )
		{
			*s++ = '.';
			*s++ = '*';
		}
		*s++ = conv == 'F' ? 'f' : conv; // %F is C99 as well
		*s = 0;

		if( prec >= 0 )
			sprintf( tmp, spec, prec, v );
		else
			sprintf( tmp, spec, v );

		if( *digits == '-' )
		{
			prefix = "-";
			digits++;
		}
		n = (int)strlen( digits );
	}

	if( !*prefix )
		prefix = ( flags & FL_PLUS ) ? "+" : ( flags & FL_SPACE ) ? " " : "";

	if(( flags & FL_ZERO ) && !( flags & FL_LEFT ))
	{
		zeros = width - (int)strlen( prefix ) - n;
		if( zeros < 0 )
			zeros = 0;
	}

	Number( o, prefix, zeros, digits, n, width, flags );
}

int vsnprintf( char *buf, size_t size, const char *fmt, va_list ap )
{
	out_t o;

	o.buf = buf;
	o.size = size ? size - 1 : 0;
	o.len = 0;

	while( *fmt )
	{
		const char *start = fmt;
		int flags = 0, width = 0, prec = -1;
		enum { L_INT, L_CHAR, L_SHORT, L_LONG, L_LLONG, L_LDBL } length = L_INT;
		char c;

		while( *fmt && *fmt != '%' )
			fmt++;

		if( fmt != start )
		{
			Out( &o, start, fmt - start );
			continue;
		}

		fmt++;

		for( ;; fmt++ )
		{
			if( *fmt == '-' ) flags |= FL_LEFT;
			else if( *fmt == '+' ) flags |= FL_PLUS;
			else if( *fmt == ' ' ) flags |= FL_SPACE;
			else if( *fmt == '#' ) flags |= FL_ALT;
			else if( *fmt == '0' ) flags |= FL_ZERO;
			else break;
		}

		if( *fmt == '*' )
		{
			width = va_arg( ap, int );
			if( width < 0 )
			{
				flags |= FL_LEFT;
				width = -width;
			}
			fmt++;
		}
		else while( *fmt >= '0' && *fmt <= '9' )
			width = width * 10 + *fmt++ - '0';

		if( *fmt == '.' )
		{
			fmt++;
			prec = 0;
			if( *fmt == '*' )
			{
				prec = va_arg( ap, int );
				fmt++;
			}
			else while( *fmt >= '0' && *fmt <= '9' )
				prec = prec * 10 + *fmt++ - '0';
		}

		switch( *fmt )
		{
		case 'h':
			length = L_SHORT;
			if( *++fmt == 'h' )
			{
				length = L_CHAR;
				fmt++;
			}
			break;
		case 'l':
			length = L_LONG;
			if( *++fmt == 'l' )
			{
				length = L_LLONG;
				fmt++;
			}
			break;
		case 'q':
		case 'j':
			length = L_LLONG;
			fmt++;
			break;
		case 'z':
		case 't':
			length = sizeof( size_t ) == sizeof( int ) ? L_INT : L_LONG;
			fmt++;
			break;
		case 'L':
			length = L_LDBL;
			fmt++;
			break;
		}

		c = *fmt;
		if( !c )
			break;
		fmt++;

		switch( c )
		{
		case 'd':
		case 'i':
		{
			long long v;

			if( length == L_LLONG || length == L_LDBL ) v = va_arg( ap, long long );
			else if( length == L_LONG ) v = va_arg( ap, long );
			else v = va_arg( ap, int );

			if( length == L_SHORT ) v = (short)v;
			else if( length == L_CHAR ) v = (signed char)v;

			Integer( &o, v < 0 ? 0ULL - (unsigned long long)v : (unsigned long long)v, v < 0, 'd', width, prec, flags );
			break;
		}
		case 'u':
		case 'x':
		case 'X':
		case 'o':
		{
			unsigned long long v;

			if( length == L_LLONG || length == L_LDBL ) v = va_arg( ap, unsigned long long );
			else if( length == L_LONG ) v = va_arg( ap, unsigned long );
			else v = va_arg( ap, unsigned int );

			if( length == L_SHORT ) v = (unsigned short)v;
			else if( length == L_CHAR ) v = (unsigned char)v;

			Integer( &o, v, 0, c, width, prec, flags );
			break;
		}
		case 'p':
			Integer( &o, (size_t)va_arg( ap, void * ), 0, 'x', width, prec, flags | FL_ALT );
			break;
		case 'c':
		{
			char ch = (char)va_arg( ap, int );
			Number( &o, "", 0, &ch, 1, width, flags );
			break;
		}
		case 's':
		{
			const char *s = va_arg( ap, const char * );
			size_t n = 0;

			if( !s )
				s = "(null)";
			while(( prec < 0 || n < (size_t)prec ) && s[n] )
				n++;
			Number( &o, "", 0, s, (int)n, width, flags );
			break;
		}
		case 'e': case 'E':
		case 'f': case 'F':
		case 'g': case 'G':
			if( length == L_LDBL )
				Float( &o, (double)va_arg( ap, long double ), c, width, prec, flags );
			else Float( &o, va_arg( ap, double ), c, width, prec, flags );
			break;
		case 'n':
			(void)va_arg( ap, int * );
			break;
		case '%':
			Out( &o, "%", 1 );
			break;
		default:
			Out( &o, start, fmt - start );
			break;
		}
	}

	if( size )
		buf[o.len < o.size ? o.len : o.size] = 0;

	return (int)o.len;
}

int snprintf( char *buf, size_t size, const char *fmt, ... )
{
	va_list ap;
	int len;

	va_start( ap, fmt );
	len = vsnprintf( buf, size, fmt, ap );
	va_end( ap );

	return len;
}

int vasprintf( char **out, const char *fmt, va_list ap )
{
	va_list copy;
	int len;

	va_copy( copy, ap );
	len = vsnprintf( NULL, 0, fmt, copy );
	va_end( copy );

	*out = malloc( (size_t)len + 1 );
	if( !*out )
		return -1;

	return vsnprintf( *out, (size_t)len + 1, fmt, ap );
}

int asprintf( char **out, const char *fmt, ... )
{
	va_list ap;
	int len;

	va_start( ap, fmt );
	len = vasprintf( out, fmt, ap );
	va_end( ap );

	return len;
}
#else
typedef int irix_printf_unused; // not an empty file elsewhere
#endif
