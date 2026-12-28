/****************************************************************************
*  Copyright 2026 ZJY <Email:zhujinyuan818@gmail.com>                       *
*                                                                           *
*  Licensed under the Apache License, Version 2.0 (the "License");          *
*  you may not use this file except in compliance with the License.         *
*  You may obtain a copy of the License at                                  *
*                                                                           *
*     http://www.apache.org/licenses/LICENSE-2.0                            *
*                                                                           *
*
*  Unless required by applicable law or agreed to in writing, software      *
*  distributed under the License is distributed on an "AS IS" BASIS,        *
*  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. *
*  See the License for the specific language governing permissions and      *
*  limitations under the License.                                           *
*                                                                           *
****************************************************************************/

#ifndef __EMB_CONFIG_H__
#define __EMB_CONFIG_H__

#ifdef   __cplusplus
extern "C" {
#endif

/*============================ CONFIGURATION =================================*/
// <<< Use Configuration Wizard in Context Menu >>>

/*----------------------------------------------------------------------------*
 * Diagnostics                                                                *
 *----------------------------------------------------------------------------*/

// <h> Diagnostics

// <q> Enable Assertions
// <i> Enables runtime assertion checks using emb_assert().
// <i> Default: 1
#ifndef __EMB_CONFIG_ASSERT_ENABLE__
#   define __EMB_CONFIG_ASSERT_ENABLE__                     1
#endif

// <q> Enable Logging
// <i> Enables diagnostic log output.
// <i> Default: 1
#ifndef __EMB_CONFIG_LOG_ENABLE__
#   define __EMB_CONFIG_LOG_ENABLE__                        1
#endif

// <q> Enable ANSI Colors
// <i> Enables ANSI escape sequences in diagnostic output.
// <i> Disable if the output terminal does not support ANSI colors.
// <i> Default: 1
#ifndef __EMB_CONFIG_ANSI_COLOR_ENABLE__
#   define __EMB_CONFIG_ANSI_COLOR_ENABLE__                 1
#endif

// </h>

/*----------------------------------------------------------------------------*
 * System Services                                                            *
 *----------------------------------------------------------------------------*/

// <h> System Services

// <q> Enable Critical Section Protection
// <i> Protects shared resources from concurrent access.
// <i> Requires platform-specific critical section macros.
// <i> See PORT CONFIGURATION in this file for details.
// <i> Disable only if concurrent access is otherwise prevented.
// <i> Default: 0
#ifndef __EMB_CONFIG_CRITICAL_ENABLE__
#   define __EMB_CONFIG_CRITICAL_ENABLE__                   0
#endif

// </h>

/*----------------------------------------------------------------------------*
 * Components                                                                 *
 *----------------------------------------------------------------------------*/

// <h> Components

// <h> Button (EMB_BTN)
// <i> Configures the scan period and default button timing parameters.

// <o> Scan Period [ms] <1-20>
// <i> Specifies the scan period used for button timing calculations.
// <i> The application must call emb_btn_scan() at this interval.
// <i> Default: 1
#ifndef __EMB_CONFIG_BTN_SCAN_PERIOD_MS__
#   define __EMB_CONFIG_BTN_SCAN_PERIOD_MS__                1U
#endif

// <h> Default Timing Parameters
// <i> Specifies the default timing parameters for button instances.

// <o> Debounce Time [ms] <10-50>
// <i> Specifies the time required for the input state to stabilize.
// <i> Default: 20
#ifndef __EMB_CONFIG_BTN_DEFAULT_DEBOUNCE_MS__
#   define __EMB_CONFIG_BTN_DEFAULT_DEBOUNCE_MS__           20U
#endif

// <o> Click Window [ms] <20-1000>
// <i> Specifies the maximum press duration recognized as a click.
// <i> Default: 300
#ifndef __EMB_CONFIG_BTN_DEFAULT_CLICK_MS__
#   define __EMB_CONFIG_BTN_DEFAULT_CLICK_MS__              300U
#endif

// <o> Double-Click Window [ms] <20-1000>
// <i> Specifies the maximum interval between two clicks.
// <i> Default: 300
#ifndef __EMB_CONFIG_BTN_DEFAULT_DOUBLE_CLICK_MS__
#   define __EMB_CONFIG_BTN_DEFAULT_DOUBLE_CLICK_MS__       300U
#endif

// <o> Combination Window [ms] <10-500>
// <i> Specifies the maximum interval between the first and last
// <i> button presses in a combination.
// <i> Default: 100
#ifndef __EMB_CONFIG_BTN_DEFAULT_COMBO_WINDOW_MS__
#   define __EMB_CONFIG_BTN_DEFAULT_COMBO_WINDOW_MS__       100U
#endif

// <o> Long-Press Threshold [ms] <100-10000>
// <i> Specifies how long a button must remain pressed before
// <i> a long-press event is generated.
// <i> Default: 1000
#ifndef __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_MS__
#   define __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_MS__         1000U
#endif

// <o> Long-Press Repeat Interval [ms] <10-2000>
// <i> Specifies the interval between successive repeat events
// <i> while the button remains pressed.
// <i> Default: 200
#ifndef __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_REPEAT_MS__
#   define __EMB_CONFIG_BTN_DEFAULT_LONG_PRESS_REPEAT_MS__  200U
#endif

// </h>
// </h>
// </h>

// <<< end of configuration section >>>

/*============================ PORT CONFIGURATION ============================*/

#if (__EMB_CONFIG_ASSERT_ENABLE__) || (__EMB_CONFIG_LOG_ENABLE__)
/**
 * @brief  Output backend for assertions and logging.
 *
 * @note   The output function must be printf-compatible and declared
 *         before use.
 *
 *         To redirect output, replace printf below with your platform's
 *         output function. Alternatively, define __EMB_PRINTF__ before
 *         including this header.
 */
#ifndef __EMB_PRINTF__
#   include <stdio.h>
#   define __EMB_PRINTF__(...)          printf(__VA_ARGS__)
#endif

#else
#   undef  __EMB_PRINTF__
#   define __EMB_PRINTF__(...)          ((void)0)
#endif  /* __EMB_CONFIG_ASSERT_ENABLE__ || __EMB_CONFIG_LOG_ENABLE__ */


#if (__EMB_CONFIG_CRITICAL_ENABLE__ == 1)
/**
 * @brief  Platform-specific critical section protection.
 *
 * @note   The implementation must save the current synchronization
 *         state on entry and restore it on exit.
 *
 *         To configure these macros here, change #if 0 to #if 1 and
 *         replace the board_* examples below. Alternatively, define
 *         all three macros before including this header.
 */
#if 0
#   define EMB_CRITICAL_STATE_TYPE      board_critical_state_t
#   define EMB_ENTER_CRITICAL(state)    ((state) = board_enter_critical())
#   define EMB_EXIT_CRITICAL(state)     board_exit_critical(state)
#endif
#endif  /* __EMB_CONFIG_CRITICAL_ENABLE__ */


#if 0
/**
 * @brief  Type alignment query for unsupported compilers.
 *
 * @param  type  The type whose alignment is queried.
 * @return The alignment requirement in bytes.
 *
 * @note   Required only when the compiler port cannot provide EMB_ALIGNOF.
 *
 *         To enable this fallback, change #if 0 to #if 1 and replace
 *         __alignof__(type) with your compiler's alignment operator.
 */
#ifndef EMB_PORT_ALIGNOF
#   define EMB_PORT_ALIGNOF(type)       __alignof__(type)
#endif
#endif


/* No further user configuration is required below this point. */

/*============================ CONFIGURATION CHECKS ==========================*/

#if (__EMB_CONFIG_BTN_SCAN_PERIOD_MS__ < 1U) ||                                 \
    (__EMB_CONFIG_BTN_SCAN_PERIOD_MS__ > 20U)
#   error "__EMB_CONFIG_BTN_SCAN_PERIOD_MS__ must be within [1, 20] ms."
#endif


#if (__EMB_CONFIG_CRITICAL_ENABLE__ == 0)
#   if defined(EMB_ENTER_CRITICAL) ||                                           \
       defined(EMB_EXIT_CRITICAL)  ||                                           \
       defined(EMB_CRITICAL_STATE_TYPE)
#       error "Protection is off. Enable it or remove critical section macros."
#   endif
#elif (__EMB_CONFIG_CRITICAL_ENABLE__ == 1)
#   ifndef EMB_CRITICAL_STATE_TYPE
#       error "Missing state type. Define EMB_CRITICAL_STATE_TYPE."
#   endif
#   ifndef EMB_ENTER_CRITICAL
#       error "Missing entry macro. Define EMB_ENTER_CRITICAL(state)."
#   endif
#   ifndef EMB_EXIT_CRITICAL
#       error "Missing exit macro. Define EMB_EXIT_CRITICAL(state)."
#   endif
#else
#   error "__EMB_CONFIG_CRITICAL_ENABLE__ must be either 0 or 1."
#endif  /* __EMB_CONFIG_CRITICAL_ENABLE__ */


/*============================ INTERNAL DEFINITIONS ==========================*/

#if (__EMB_CONFIG_CRITICAL_ENABLE__ == 1) && defined(EMB_CRITICAL_STATE_TYPE)

typedef EMB_CRITICAL_STATE_TYPE emb_critical_state_t;

#elif (__EMB_CONFIG_CRITICAL_ENABLE__ == 0)

typedef unsigned int emb_critical_state_t;

#   ifndef EMB_ENTER_CRITICAL
#       define EMB_ENTER_CRITICAL(state)    do { (state) = 0U;  } while (0)
#   endif
#   ifndef EMB_EXIT_CRITICAL
#       define EMB_EXIT_CRITICAL(state)     do { (void)(state); } while (0)
#   endif

#endif


/*============================ END ===========================================*/

#ifdef   __cplusplus
}
#endif
#endif /* __EMB_CONFIG_H__ */
