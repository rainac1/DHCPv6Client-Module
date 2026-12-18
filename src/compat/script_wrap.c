#include <stdbool.h>

void __real_script_call(const char *status, int delay, bool resume);

/*
 * Eliminate odhcp6c's default 10-second script_sync_delay without patching
 * upstream source, while preserving the 1-second script_accu_delay debounce.
 */
void __wrap_script_call(const char *status, int delay, bool resume)
{
	if (delay > 1)
		delay = 0;
	__real_script_call(status, delay, resume);
}
