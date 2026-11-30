/* SPDX-License-Identifier: Apache-2.0 */
/*
 * Copyright (c) 2026 EPAM Systems
 *
 * Xenlib Operating System Abstraction Layer reference counter interface
 */

#ifndef XENLIB_OSAL_REFCOUNT_H
#define XENLIB_OSAL_REFCOUNT_H

#include <xenlib_osal_platform.h>

/**
 * Initialize a saturating reference counter to one.
 *
 * No other thread may access the counter until initialization completes.
 */
extern void xenlib_osal_refcount_init(xenlib_osal_refcount_t *ref);

/**
 * Atomically increment a reference counter that is already non-zero.
 *
 * The caller must already hold a reference. A zero counter cannot be revived.
 * On overflow, the counter saturates and remains permanently non-zero.
 */
extern void xenlib_osal_refcount_get(xenlib_osal_refcount_t *ref);

/**
 * Atomically decrement a non-zero reference counter.
 *
 * Exactly one caller observes the transition from one to zero. A saturated
 * counter remains permanently non-zero.
 *
 * @return true if the counter reached zero, false otherwise.
 */
extern bool xenlib_osal_refcount_put(xenlib_osal_refcount_t *ref);

#endif /* XENLIB_OSAL_REFCOUNT_H */
