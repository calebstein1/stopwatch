#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

#include <signal.h>
#include <time.h>
#include <unistd.h>

#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) || defined(__DragonFly__)
#include <sys/time.h>
#else
#define	timespecsub(tsp, usp, vsp)					\
	do {								\
		(vsp)->tv_sec = (tsp)->tv_sec - (usp)->tv_sec;		\
		(vsp)->tv_nsec = (tsp)->tv_nsec - (usp)->tv_nsec;	\
		if ((vsp)->tv_nsec < 0) {				\
			(vsp)->tv_sec--;				\
			(vsp)->tv_nsec += 1000000000L;			\
		}							\
	} while (0)
#endif

void
sigint_handler(int sig)
{
	(void)sig;
	(void)write(STDOUT_FILENO, "\n", 1);

	_exit(0);
}

int
main(void)
{
	struct timespec start;
	struct timespec cur;
	struct timespec normal;
	struct timespec interval = { .tv_nsec = 10000000 };

	(void)signal(SIGINT, sigint_handler);

	(void)clock_gettime(CLOCK_MONOTONIC, &start);

	for (;;)
	{
		(void)clock_gettime(CLOCK_MONOTONIC, &cur);
		timespecsub(&cur, &start, &normal);
		(void)printf("\r%5jd:%02jd:%02ld", (intmax_t)normal.tv_sec / 60, (intmax_t)normal.tv_sec % 60, normal.tv_nsec / 10000000);
		(void)fflush(stdout);
		(void)nanosleep(&interval, NULL);
	}

	return 0;
}
