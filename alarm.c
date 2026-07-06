#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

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

#define	timespeccmp(tsp, usp, cmp)					\
	(((tsp)->tv_sec == (usp)->tv_sec) ?				\
	    ((tsp)->tv_nsec cmp (usp)->tv_nsec) :			\
	    ((tsp)->tv_sec cmp (usp)->tv_sec))
#endif

void
sigint_handler(int sig)
{
	(void)sig;
	(void)write(STDOUT_FILENO, "\n", 1);

	_exit(0);
}

int
main(int argc, char *argv[])
{
	struct timespec init;
	struct timespec start;
	struct timespec cur;
	struct timespec elapsed;
	struct timespec display;
	struct timespec interval = { .tv_nsec = 10000000 };
	char *delim;
	char *strend;
	long min;
	long sec;

	(void)signal(SIGINT, sigint_handler);

	if (argc < 2)
	{
		(void)fputs("Must specify alarm time\n", stderr);

		return 1;
	}

	delim = strchr(argv[1], ':');
	if (delim == NULL)
	{
		init.tv_sec = (time_t)strtol(argv[1], &strend, 10);
		init.tv_nsec = 0;
	}
	else
	{
		*delim = '\0';
		min = strtol(argv[1], NULL, 10) * 60;
		sec = strtol(++delim, &strend, 10);
		init.tv_sec = (time_t)(min + sec);
		init.tv_nsec = 0;
	}
	if (*strend != '\0')
	{
		(void)fputs("Invalid alarm time\n", stderr);

		return 1;
	}
	(void)clock_gettime(CLOCK_MONOTONIC, &start);

	for (;;)
	{
		(void)clock_gettime(CLOCK_MONOTONIC, &cur);
		timespecsub(&cur, &start, &elapsed);
		timespecsub(&init, &elapsed, &display);
		(void)printf("\r%5jd:%02jd:%02ld", (intmax_t)display.tv_sec / 60, (intmax_t)display.tv_sec % 60, display.tv_nsec / 10000000);
		(void)fflush(stdout);
		if (timespeccmp(&elapsed, &init, >=))
		{
			(void)puts("\r    0:00:00\a");

			break;
		}
		(void)nanosleep(&interval, NULL);
	}

	return 0;
}
