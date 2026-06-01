/*
 * Copyright (c) 2026, Kiryl Shutsemau. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdint.h>

#include <common/debug.h>
#include <plat/common/platform.h>
#include <plat/common/sdei_nmi.h>
#include <smccc_helpers.h>

#include <platform_def.h>

uintptr_t sdei_nmi_handle_trigger(uint64_t target_mpidr, void *handle)
{
	if (plat_core_pos_by_mpidr(target_mpidr) < 0) {
		/*
		 * Also the probe path: Linux fires an invalid MPIDR once at
		 * boot to detect whether this service exists, expecting
		 * exactly this return with no SGI raised.
		 */
		SMC_RET1(handle, SMC_ARCH_CALL_INVAL_PARAM);
	}

	INFO("sdei_nmi: trigger -> MPIDR 0x%lx (SGI %u, G0)\n",
	     (unsigned long)target_mpidr, PLAT_SDEI_SGI_PRIVATE);
	plat_ic_raise_el3_sgi(PLAT_SDEI_SGI_PRIVATE, target_mpidr);
	SMC_RET1(handle, SMC_OK);
}
