/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: ISC
 */

/*
 * ptp-settai.c
 *	Set or show the kernel TAI-UTC offset (CLOCK_TAI - CLOCK_REALTIME)
 *
 * phc2sys started with a fixed -O offset converts the PHC (TAI) to
 * CLOCK_REALTIME (UTC) but never programs the kernel TAI-UTC offset; it only
 * does so when the offset is learned from ptp4l via pmc (-a / -w). Kernel
 * users of the offset, such as the nss-dp PPS_IN callback that converts PHC
 * timestamps to UTC, then see 0 and report TAI time as UTC.
 *
 * Usage: ptp-settai [<tai-utc-seconds>]
 *	no argument	show the current kernel TAI-UTC offset
 *	<seconds>	set the offset (e.g. 37), requires CAP_SYS_TIME
 */

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/timex.h>

int main(int argc, char **argv)
{
	struct timex tx;
	char *end;
	long offset;

	if (argc > 2 || (argc == 2 && (!strcmp(argv[1], "-h") ||
				       !strcmp(argv[1], "--help")))) {
		fprintf(stderr, "usage: %s [<tai-utc-seconds>]\n", argv[0]);
		return argc > 2;
	}

	if (argc == 2) {
		errno = 0;
		offset = strtol(argv[1], &end, 10);
		if (errno || end == argv[1] || *end || offset < 0 ||
		    offset > INT_MAX) {
			fprintf(stderr, "%s: invalid offset '%s'\n",
				argv[0], argv[1]);
			return 1;
		}

		memset(&tx, 0, sizeof(tx));
		tx.modes = ADJ_TAI;
		tx.constant = offset;
		if (adjtimex(&tx) < 0) {
			fprintf(stderr, "%s: adjtimex(ADJ_TAI): %s\n",
				argv[0], strerror(errno));
			return 1;
		}
	}

	memset(&tx, 0, sizeof(tx));
	if (adjtimex(&tx) < 0) {
		fprintf(stderr, "%s: adjtimex: %s\n", argv[0], strerror(errno));
		return 1;
	}

	printf("TAI-UTC offset: %d s\n", tx.tai);
	return 0;
}
