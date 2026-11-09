/**
 *******************************************************************************
 *
 * @file stf_tag_platform.c
 *
 * @brief Platform For stf tag
 *
 * Copyright (C) Atmosic 2025-2026
 *
 * SPDX-License-Identifier: LicenseRef-Atmosic
 *
 *******************************************************************************
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "stf_tag_platform.h"
#ifdef CONFIG_ATM_STF_MULTI_MODE
#include "TagConfig.h"
#include "TagCore.h"
#include "TagInterop.h"
#include "TagNV.h"
#endif

LOG_MODULE_DECLARE(multimode_consumer_tag, CONFIG_MULTIMODE_CONSUMER_TAG_LOG_LEVEL);

#ifdef CONFIG_ATM_STF_MULTI_MODE
static tag_state_notify_cb stf_tag_state_notify_cb;
static bool stf_tag_initialized;

static void stf_tag_state_notify(StfStateNotify_t state)
{
	LOG_INF("STF current state %u", state);
	tag_event_t tag_st = TAG_EVENT_INVALID;

	switch (state) {
	// upair stf tag will invoke system reboot, so no need to handle unpair state
	case STF_STATE_INIT_DONE:
		tag_st = TAG_EVENT_INIT_DONE;
		break;
	case STF_STATE_ONBOARDING_START:
		tag_st = TAG_EVENT_PAIRING;
		break;
	case STF_STATE_ONBOARDING_COMPLETE:
		tag_st = TAG_EVENT_PAIRED;
		break;
	case STF_STATE_ONBOARDING_FAIL:
		tag_st = TAG_EVENT_UNPAIRED;
		break;
	default:
		LOG_WRN("STF current state %u not handled", state);
		break;
	}

	if (stf_tag_state_notify_cb) {
		stf_tag_state_notify_cb(tag_st, TAG_TYPE_STF);
	}
}

static void stf_tag_interop_init(void)
{
	if (stf_tag_initialized) {
		return;
	}
	stf_tag_initialized = true;
	TagInteropInit(stf_tag_state_notify);
}
#endif

static void stf_tag_platform_init(tag_state_notify_cb fn_cb)
{
	LOG_INF("STF init");
#ifdef CONFIG_ATM_STF_MULTI_MODE
	stf_tag_state_notify_cb = fn_cb;
	stf_tag_interop_init();
#else
	// Adv will start automatically after TagStart() when CONFIG_ATM_STF_MULTI_MODE=n
	TagStart();
#endif
}

static void stf_tag_platform_reset(void)
{
	LOG_INF("STF reset");
#ifdef CONFIG_ATM_STF_MULTI_MODE
	/* Factory reset may run before STF is selected; TagCleanup needs the context */
	stf_tag_interop_init();
#endif
	TagCleanup();
}

#ifdef CONFIG_ATM_STF_MULTI_MODE
static void stf_tag_platform_start(void)
{
	LOG_INF("STF start");
	TagInteropStart();
}

static void stf_tag_platform_stop(void)
{
	LOG_INF("STF stop");
	TagInteropStop();
}

static bool stf_tag_platform_is_paired(void)
{
	bool is_paired;

	if (stf_tag_initialized) {
		is_paired = TagInteropIsOnboarded();
	} else {
		/* The onboarded flag is only loaded by TagInit, read NV directly */
		TagNVData_t nv_data;

		is_paired = (TagNVInit() == TAG_ERROR_NONE) &&
			    (TagNVLoad(TAG_NV_ONBOARDED, &nv_data) == TAG_ERROR_NONE) &&
			    (nv_data.data.onboarded == TAG_ONBOARDED_VALUE_ONBOARDED);
	}
	LOG_INF("STF is paired %d", is_paired);
	return is_paired;
}
#endif

void stf_tag_platform_hdlrs_get(tag_hdlrs_t *hdlrs)
{
	hdlrs->init = stf_tag_platform_init;
	hdlrs->reset = stf_tag_platform_reset;
#ifdef CONFIG_ATM_STF_MULTI_MODE
	hdlrs->start = stf_tag_platform_start;
	hdlrs->stop = stf_tag_platform_stop;
	hdlrs->is_paired = stf_tag_platform_is_paired;
#endif
}
