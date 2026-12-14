#include "../ft_printf.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static char	outbuf[8192];
static int	total = 0;
static int	failures = 0;

#define CHECK(expected, ...) do { \
	int		pipefd[2]; \
	int		saved; \
	ssize_t	nread; \
	ssize_t	total_read; \
	size_t	ret; \
	total++; \
	fflush(stdout); \
	if (pipe(pipefd) == -1) \
	{ \
		failures++; \
		printf("FAIL: pipe() failed\n"); \
		break; \
	} \
	saved = dup(STDOUT_FILENO); \
	dup2(pipefd[1], STDOUT_FILENO); \
	close(pipefd[1]); \
	ret = ft_printf(__VA_ARGS__); \
	fflush(stdout); \
	dup2(saved, STDOUT_FILENO); \
	close(saved); \
	total_read = 0; \
	while ((nread = read(pipefd[0], outbuf + total_read, \
		sizeof(outbuf) - 1 - (size_t)total_read)) > 0) \
		total_read += nread; \
	close(pipefd[0]); \
	outbuf[total_read] = '\0'; \
	if (ret != strlen(expected) || strcmp(outbuf, expected) != 0) \
	{ \
		failures++; \
		printf("FAIL: expected [%s] (len %zu), got [%s] (ret %zu)\n", \
			expected, strlen(expected), outbuf, ret); \
	} \
	else \
		printf("PASS: [%s]\n", expected); \
} while (0)

static void	test_char_null(void)
{
	int		pipefd[2];
	int		saved;
	ssize_t	nread;
	ssize_t	total_read;
	size_t	ret;

	total++;
	fflush(stdout);
	if (pipe(pipefd) == -1)
	{
		failures++;
		printf("FAIL: pipe() failed\n");
		return ;
	}
	saved = dup(STDOUT_FILENO);
	dup2(pipefd[1], STDOUT_FILENO);
	close(pipefd[1]);
	ret = ft_printf("%c", 0);
	fflush(stdout);
	dup2(saved, STDOUT_FILENO);
	close(saved);
	total_read = 0;
	while ((nread = read(pipefd[0], outbuf + total_read,
		sizeof(outbuf) - 1 - (size_t)total_read)) > 0)
		total_read += nread;
	close(pipefd[0]);
	if (ret != 1 || total_read != 1 || outbuf[0] != '\0')
	{
		failures++;
		printf("FAIL: %%c with '\\0', ret=%zu read=%zd\n", ret, total_read);
	}
	else
		printf("PASS: %%c with '\\0'\n");
}

int	main(void)
{
	int		x;
	char	exp[64];

	CHECK("", "");
	CHECK("hello", "hello");
	CHECK("A", "%c", 'A');
	test_char_null();
	CHECK("hello world", "%s", "hello world");
	CHECK("", "%s", "");
	CHECK("(null)", "%s", (char *)NULL);
	CHECK("0", "%d", 0);
	CHECK("42", "%d", 42);
	CHECK("-42", "%d", -42);
	CHECK("2147483647", "%d", INT_MAX);
	CHECK("-2147483648", "%d", INT_MIN);
	CHECK("42", "%i", 42);
	CHECK("-42", "%i", -42);
	CHECK("0", "%u", 0u);
	CHECK("42", "%u", 42u);
	CHECK("4294967295", "%u", UINT_MAX);
	CHECK("0", "%x", 0u);
	CHECK("ff", "%x", 255u);
	CHECK("deadbeef", "%x", 3735928559u);
	CHECK("ffffffff", "%x", 4294967295u);
	CHECK("0", "%X", 0u);
	CHECK("FF", "%X", 255u);
	CHECK("DEADBEEF", "%X", 3735928559u);
	CHECK("%", "%%");
	CHECK("100%", "100%%");
	CHECK("0x0", "%p", (void *)NULL);
	x = 42;
	snprintf(exp, sizeof(exp), "%p", (void *)&x);
	CHECK(exp, "%p", (void *)&x);
	snprintf(exp, sizeof(exp), "%p", (void *)"hello");
	CHECK(exp, "%p", (void *)"hello");
	CHECK("x=42 (2a)", "%s=%d (%x)", "x", 42, 42u);
	CHECK("A hello -1 ff %", "%c %s %d %x %%", 'A', "hello", -1, 255u);
	printf("\n%d/%d tests passed\n", total - failures, total);
	if (failures != 0)
		return (1);
	return (0);
}
