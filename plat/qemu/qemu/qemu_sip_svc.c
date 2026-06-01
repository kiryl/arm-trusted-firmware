/*
 * Copyright (c) 2026, Kiryl Shutsemau. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <common/debug.h>
#include <common/runtime_svc.h>
#include <plat/common/sdei_nmi.h>
#include <smccc_helpers.h>

/*
 * SiP SMC service: cross-CPU NMI trigger for the SDEI-NMI prototype.
 *
 * 0xC200_1000 is a placeholder FID in QEMU's SiP range. The intent is
 * that Arm standardises a well-known FID for this; until then the Linux
 * driver hard-codes the same value and a deploying vendor picks one in
 * their own SiP range. Either way the kernel probes for the service by
 * calling the FID (see sdei_nmi_handle_trigger()), so the value is not
 * baked into a DT/ACPI binding.
 *
 * 0xC200_1000 sits clear of the SMCCC-reserved 0x...FF** range and does
 * not collide with any other plat/qemu SiP allocation.
 */

#define QEMU_SIP_SVC_NMI_TRIGGER	U(0xC2001000)

static uintptr_t qemu_sip_smc_handler(uint32_t smc_fid,
				      u_register_t x1,
				      u_register_t x2,
				      u_register_t x3,
				      u_register_t x4,
				      void *cookie,
				      void *handle,
				      u_register_t flags)
{
	(void)x2;
	(void)x3;
	(void)x4;
	(void)cookie;

	if (!is_caller_non_secure(flags)) {
		ERROR("qemu_sip: rejected secure-world SMC (fid 0x%x)\n",
		      smc_fid);
		SMC_RET1(handle, SMC_UNK);
	}

	switch (smc_fid) {
	case QEMU_SIP_SVC_NMI_TRIGGER:
		return sdei_nmi_handle_trigger(x1, handle);
	default:
		WARN("qemu_sip: unhandled SMC fid 0x%x\n", smc_fid);
		SMC_RET1(handle, SMC_UNK);
	}
}

static int32_t qemu_sip_smc_setup(void)
{
	return 0;
}

DECLARE_RT_SVC(
	qemu_sip_svc,
	OEN_SIP_START,
	OEN_SIP_END,
	SMC_TYPE_FAST,
	qemu_sip_smc_setup,
	qemu_sip_smc_handler
);
