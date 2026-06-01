/*
 * Copyright (c) 2026, Kiryl Shutsemau. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef SDEI_NMI_H
#define SDEI_NMI_H

#include <stdint.h>

/*
 * SDEI-based cross-CPU NMI: platform-agnostic SMC dispatch.
 *
 * A platform with SDEI_SUPPORT=1 routes the well-known cross-CPU NMI
 * trigger FID to this helper from its SiP (or, once standardised, SDEI)
 * runtime service. The shared parts -- MPIDR validation and raising
 * PLAT_SDEI_SGI_PRIVATE -- live here; the platform only owns the FID it
 * claims and the dispatch switch.
 *
 * Discovery is deliberately probe-by-call rather than DT/ACPI
 * advertisement: the Linux side issues the trigger FID once with an
 * invalid MPIDR. A firmware that implements the service returns
 * SMC_ARCH_CALL_INVAL_PARAM (no side effect); one that doesn't returns
 * SMC_UNK. So the contract this helper MUST honour is:
 *
 *   trigger(invalid_mpidr) -> SMC_ARCH_CALL_INVAL_PARAM, no SGI raised
 *
 * which sdei_nmi_handle_trigger() does by validating before raising.
 */

/*
 * Service one cross-CPU NMI trigger SMC. @target_mpidr is validated via
 * plat_core_pos_by_mpidr(); on success the handler raises
 * PLAT_SDEI_SGI_PRIVATE at that PE via plat_ic_raise_el3_sgi(), which
 * surfaces as an SDEI event delivery to Linux.
 *
 * Returns through SMC_RET1 with SMC_OK or SMC_ARCH_CALL_INVAL_PARAM.
 */
uintptr_t sdei_nmi_handle_trigger(uint64_t target_mpidr, void *handle);

#endif /* SDEI_NMI_H */
