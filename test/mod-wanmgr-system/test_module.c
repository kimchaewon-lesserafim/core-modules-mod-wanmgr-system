/**
 * @file test_module.c
 *
 * @brief This file contains unit test of network selector
 *
 * @copyright Copyright (c) 2024, AT&T Intellectual Property. All other rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification, are permitted
 * provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of conditions
 *    and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list of
 *    conditions and the following disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 * 3. All advertising materials mentioning features or use of this software must display the
 *    following acknowledgement:  This product includes software developed by the AT&T.
 * 4. Neither the name of AT&T nor the names of its contributors may be used to endorse or
 *    promote products derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY AT&T INTELLECTUAL PROPERTY ''AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
 * SHALL AT&T INTELLECTUAL PROPERTY BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;  LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
 * DAMAGE.
 */

#include <stdlib.h>
#include <stdio.h>
#include <setjmp.h>
#include <stdarg.h>
#include <cmocka.h>
#include <string.h>

#include <amxc/amxc.h>
#include <amxc/amxc_macros.h>
#include <amxm/amxm.h>
#if defined(SAHTRACES_ENABLED)
#include <debug/sahtrace.h>
#endif
 #include <amxp/amxp.h>
 #include <amxp/amxp_signal.h>
 #include <amxp/amxp_slot.h>
 #include <amxd/amxd_dm.h>
 #include <amxd/amxd_types.h>
 #include <amxd/amxd_action.h>

#include <amxp/amxp_signal.h>
#include <amxb/amxb.h>
#include <amxb/amxb_be_mngr.h>
#include <amxb/amxb_register.h>
#include <amxb/amxb_connect.h>


#include "test_module.h"
#include "mod_wanmgr_system.h"

#define MOD_NAME "target_module"
#define MOD_PATH "../modules_under_test/" MOD_NAME ".so"
#define ME                      "mod-wmmsys-sys"
#define MOD_WANMGR_SYSTEM_CTRL  "mod-wmmsys-ctrl"

/**
 * @brief Test `request-system-update` with valid inputs.
 *
 * This test checks that the function works correctly when provided with
 * valid arguments.
 *
 * @param state [UNUSED] Test state parameter.
 */
void test_request_system_update_valid(UNUSED void** state) {
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);
    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(bool, &args, "dummy", true);

    assert_int_equal(amxm_execute_function(MOD_NAME, MOD_WANMGR_SYSTEM_CTRL, "request-system-update", &args, &ret), 1);

    amxc_var_clean(&args);
    amxc_var_clean(&ret);
}
/**
 * @brief Test `request-system-update` with null arguments.
 *
 * This test ensures the function handles null arguments gracefully.
 *
 * @param state [UNUSED] Test state parameter.
 */

void test_request_system_update_null_args(UNUSED void** state) {
    amxc_var_t* args = NULL;
    // Call the function with NULL args and verify it still returns success
    assert_int_equal(amxm_execute_function(MOD_NAME, MOD_WANMGR_SYSTEM_CTRL, "request-system-update", args, NULL), -1);
}

// Check if the function is present
void test_has_functions(UNUSED void** state) {
    assert_true(amxm_has_function(MOD_NAME, MOD_WANMGR_SYSTEM_CTRL, "request-system-update"));
}

// Loading the network selector module
void test_can_load_module(UNUSED void** state) {
    amxm_shared_object_t* so = NULL;
    assert_int_equal(amxm_so_open(&so, MOD_NAME, MOD_PATH), 0);
}

// unloading the network selector module
void test_can_close_module(UNUSED void** state) {
    assert_int_equal(amxm_close_all(), 0);
}

int test_setup(UNUSED void** state) {
#if defined(SAHTRACES_ENABLED)
    sahTraceOpen("unittest", 0);
    sahTraceSetLevel(500);
    sahTraceAddZone(500, "mod-wanmgr-system");
#endif
    return 0;
}

int test_teardown(UNUSED void** state) {
    return 0;
}
