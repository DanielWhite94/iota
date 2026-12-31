// Builds the unchanged iota.c as a tiny Linux x86-64 program which needs no C library.
// These are the only library functions iota uses, doing no more than it needs.

static long sys(long n, long a, const void *b, long c) {
	__asm__ volatile("syscall" : "+a"(n) : "D"(a), "S"(b), "d"(c) : "rcx", "r11", "memory");
	return n;
}

// Reads one word, whatever the format.
static int scanf(const char *format, void *word) {
	char *start = word, *p = start;
	while (sys(0, 0, p, 1) > 0)
		if (*p > 32 || *p < 0) p++;
		else if (p > start) break;
	*p = 0;
	return p > start ? 1 : -1;
}

static int puts(const char *s) {
	long n = 0;
	while (s[n]) n++;
	sys(1, 1, s, n);
	return sys(1, 1, "\n", 1);
}

// Only ever used for bestmove: a move of four characters, then one more.
static int printf(const char *format, int *move, int last) {
	int s[2] = {*move, last};
	sys(1, 1, "bestmove ", 9);
	puts((char *)s);
	return 1;
}

// Nothing is buffered.
#define fflush(x) (x)

#include "../iota.c"

__attribute__((naked, externally_visible)) void _start(void) {
	__asm__("call main\n push $60\n pop %rax\n xor %edi, %edi\n syscall");
}
