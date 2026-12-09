// SPDX-License-Identifier: MIT
// The adapter half of unix_present.h for a unix library that is not one of the pinned graphics drivers: the Rosetta agent, or the
// FEX host, calls raven_unixlib_init with the shared control block when it loads the library through RAVEN_UNIXLIB_PATH, and
// dxmt/presentation.m then draws into the desktop's IOSurface slots through it. Under Wine nothing calls it, so presentation stays
// unavailable and the library can use another path.
#include "guest/protocol.h"
#include "unix_present.h"

static struct raven_control *control;

uint32_t raven_unixlib_protocol_version(void)
{
	return RAVEN_GUEST_VERSION;
}

void raven_unixlib_init(struct raven_control *shared)
{
	__atomic_store_n(&control, shared, __ATOMIC_RELEASE);
}

struct raven_control *raven_dxmt_control(void)
{
	return __atomic_load_n(&control, __ATOMIC_ACQUIRE);
}

int raven_present_available(void)
{
	return raven_dxmt_control() != 0;
}
