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

#ifndef __EMB_BTN_H__
#define __EMB_BTN_H__

/*============================ INCLUDES ======================================*/
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef   __cplusplus
extern "C" {
#endif
/*============================ MACROS ========================================*/

/**
 * \defgroup EMB_BTN Buttons
 * \brief    Physical and combination buttons. Interface only; implementation pending.
 * \{
 */

/*-------------------------------------------------*
 *                  Button Limits                  *
 *-------------------------------------------------*/
#define EMB_BTN_MAX_CLICKS              31U     //!< Maximum clicks per sequence.

/*============================ MACROFIED FUNCTIONS ===========================*/
/*============================ TYPES =========================================*/

/*-------------------------------------------------*
 *                  Button Events                  *
 *-------------------------------------------------*/
/**
 * \brief Button event flags.
 * \note  Each message carries one flag. Use bitwise OR to build an event mask.
 */
typedef enum {
    EMB_BTN_EVENT_NONE                  = 0U,

    EMB_BTN_EVENT_PRESS                 = (1U << 0),    //!< Debounced press.
    EMB_BTN_EVENT_RELEASE               = (1U << 1),    //!< Debounced release.
    EMB_BTN_EVENT_CLICK                 = (1U << 2),    //!< Completed click sequence.
    EMB_BTN_EVENT_LONG_PRESS            = (1U << 3),    //!< Long-press threshold reached.
    EMB_BTN_EVENT_LONG_PRESS_RELEASE    = (1U << 4),    //!< Release after a long press.
    EMB_BTN_EVENT_LONG_PRESS_REPEAT     = (1U << 5),    //!< Repeat while held.

    EMB_BTN_EVENT_ALL                   = (1U << 6) - 1U
} emb_btn_event_t;

/**
 * \brief Event message for callbacks and the queue.
 */
typedef struct {
    uint8_t             chId;           //!< Button ID.
    emb_btn_event_t     tEvent;         //!< Event flag.
    uint8_t             chClickCount;   //!< Click count for EMB_BTN_EVENT_CLICK only.
} emb_btn_msg_t;

/**
 * \brief Synchronous event callback. Copy the message before returning if needed.
 */
typedef void (*emb_btn_callback_t)(const emb_btn_msg_t *ptMsg);


/*-------------------------------------------------*
 *       Button Configuration and Instances        *
 *-------------------------------------------------*/
/**
 * \brief Registration settings. Start with emb_btn_default_cfg().
 */
typedef struct {
    bool              (*pfnIsPressed)(void *pTarget);   //!< Return true when pressed.
    void               *pTarget;                        //!< Reader context, or NULL if unused.
    emb_btn_callback_t  pfnCallback;                    //!< Event callback, or NULL for queue delivery.
    uint16_t            hwDebounceMs;                   //!< Debounce interval (ms).
    uint16_t            hwClickIntervalMs;              //!< Maximum gap between clicks (ms).
    uint16_t            hwLongPressMs;                  //!< Long-press threshold (ms).
    uint16_t            hwLongRepeatMs;                 //!< Long-press repeat interval (ms).
    uint8_t             chId;                           //!< Unique across buttons and combinations.
    uint8_t             chMaxClicks;                    //!< Click limit per sequence, up to EMB_BTN_MAX_CLICKS.
} emb_btn_cfg_t;

typedef struct emb_btn_t emb_btn_t;
/**
 * \brief Button instance. Do not move, copy or edit it after registration.
 */
struct emb_btn_t {
    emb_btn_t           *ptNext;        //!< Next registered button.
    emb_btn_cfg_t       tCFG;           //!< Registration settings.
    uint32_t            wHoldTime;      //!< Time since the debounced press.
    uint16_t            hwTimer;        //!< Gesture timer.
    uint16_t            hwIntegrator;   //!< Debounce accumulator.
    uint8_t             chState;        //!< Gesture state.
    uint8_t             chClickCount;   //!< Clicks in the current sequence.
    uint8_t             chEventMask;    //!< Events enabled for delivery.
    uint8_t             chFlags;        //!< Internal state flags.
};

/**
 * \brief Combination button. Pass `&tCombo.tBase` to control and status functions.
 */
typedef struct {
    emb_btn_t           tBase;          //!< Logical button instance.
    emb_btn_t *const   *pptMembers;     //!< Array of member pointers.
    uint8_t             chMemberCount;  //!< Number of members.
    uint16_t            hwWindows;      //!< Combination window.
    uint16_t            hwTimer;        //!< Window timer.
} emb_btn_combo_t;

/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/

// Function documentation
/**
 * \fn          bool emb_btn_init(emb_btn_msg_t *ptBuffer, uint32_t wCapacity)
 * \brief       Initialize the driver once before registering buttons.
 * \param[out]  ptBuffer   Caller-owned message array. Keep it valid while in use.
 * \param[in]   wCapacity  Array capacity in messages, not bytes.
 * \return      true on success, false on failure.
 * \note        Pass `NULL, 0` for callback-only operation.
 */
/**
 * \fn          emb_btn_cfg_t emb_btn_default_cfg(void)
 * \brief       Get the default button configuration.
 * \return      Default timing with single-click recognition (`chMaxClicks = 1`).
 */
/**
 * \fn          bool emb_btn_register(emb_btn_t *ptThis, const emb_btn_cfg_t *ptCFG)
 * \brief       Register a physical button.
 * \param[out]  ptThis  Caller-owned button instance.
 * \param[in]   ptCFG   Settings with a valid input reader.
 * \return      true on success, false on failure.
 * \note        Registration copies the settings. Keep the instance and reader context valid.
 *              Supply a callback if the queue is disabled.
 */
/**
 * \fn          bool emb_btn_register_combo(emb_btn_combo_t *ptThis, const emb_btn_cfg_t *ptCFG, emb_btn_t *const *pptMembers, uint8_t chMemberCount)
 * \brief       Register a combination using the debounced states of its members.
 * \param[out]  ptThis         Caller-owned combination instance.
 * \param[in]   ptCFG          Settings. The reader and its context are ignored.
 * \param[in]   pptMembers     Array of distinct registered buttons. Keep it valid and unchanged.
 * \param[in]   chMemberCount  Number of members, at least two.
 * \return      true on success, false on failure.
 * \note        Supply a callback if the queue is disabled. Pressing all members within
 *              `__EMB_CONFIG_BTN_DEFAULT_COMBO_WINDOW_MS__` suppresses member events.
 */
/**
 * \fn          void emb_btn_scan(void)
 * \brief       Scan all buttons every `__EMB_CONFIG_BTN_SCAN_PERIOD_MS__` milliseconds.
 * \warning     Readers and callbacks run synchronously. When scanning from an interrupt,
 *              use only nonblocking, interrupt-safe handlers.
 */
/**
 * \fn          bool emb_btn_get_event(emb_btn_msg_t *ptMsg)
 * \brief       Remove the oldest queued event.
 * \param[out]  ptMsg  Destination for one message.
 * \return      true if a message was read, false if the queue is empty or disabled.
 */
/**
 * \fn          void emb_btn_enable_event(emb_btn_t *ptThis, uint8_t chMask)
 * \brief       Enable the selected events without changing other flags.
 * \param[in,out] ptThis  Registered button or combination base.
 * \param[in]     chMask  Event flags to enable.
 */
/**
 * \fn          void emb_btn_disable_event(emb_btn_t *ptThis, uint8_t chMask)
 * \brief       Disable the selected events without stopping gesture recognition.
 * \param[in,out] ptThis  Registered button or combination base.
 * \param[in]     chMask  Event flags to disable.
 */
/**
 * \fn          bool emb_btn_is_pressed(const emb_btn_t *ptThis)
 * \brief       Read the debounced state regardless of event delivery.
 * \param[in]   ptThis  Registered button or combination base.
 * \return      true if pressed, false if released.
 */
/**
 * \fn          bool emb_btn_is_holding(const emb_btn_t *ptThis)
 * \brief       Check for an ongoing long press.
 * \param[in]   ptThis  Registered button or combination base.
 * \return      true if the long-press threshold has been reached and the button is still pressed.
 */

/*-------------------------------------------------*
 *                 Initialization                  *
 *-------------------------------------------------*/
extern bool            emb_btn_init            (emb_btn_msg_t *ptBuffer, uint32_t wCapacity);
extern emb_btn_cfg_t   emb_btn_default_cfg     (void);
extern bool            emb_btn_register        (emb_btn_t *ptThis, const emb_btn_cfg_t *ptCFG);
extern bool            emb_btn_register_combo  (emb_btn_combo_t     *ptThis,
                                                const emb_btn_cfg_t *ptCFG,
                                                emb_btn_t *const    *pptMembers,
                                                uint8_t              chMemberCount);

/*-------------------------------------------------*
 *                   Processing                    *
 *-------------------------------------------------*/
extern void            emb_btn_scan            (void);
extern bool            emb_btn_get_event       (emb_btn_msg_t *ptMsg);

/*-------------------------------------------------*
 *                     Control                     *
 *-------------------------------------------------*/
extern void            emb_btn_enable_event    (emb_btn_t *ptThis, uint8_t chMask);
extern void            emb_btn_disable_event   (emb_btn_t *ptThis, uint8_t chMask);

/*-------------------------------------------------*
 *                     Status                      *
 *-------------------------------------------------*/
extern bool            emb_btn_is_pressed      (const emb_btn_t *ptThis);
extern bool            emb_btn_is_holding      (const emb_btn_t *ptThis);

/*============================ IMPLEMENTATION ================================*/

/** \} */  /* EMB_BTN */

/*============================ END ===========================================*/
#ifdef   __cplusplus
}
#endif
#endif /* __EMB_BTN_H__ */
