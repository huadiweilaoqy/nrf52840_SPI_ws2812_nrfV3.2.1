/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include"ws2812.h"
int main(void)
{
	printf("Hello World! %s\n", CONFIG_BOARD_TARGET);
	ws2812_init();
	return 0;
}
