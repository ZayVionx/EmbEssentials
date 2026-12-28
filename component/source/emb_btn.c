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

/*============================ INCLUDES ======================================*/
#include "component/include/emb_btn.h"
#include "emb_config.h"
#include "emb_common.h"

/*============================ MACROS ========================================*/

#undef EMB_BTN_LOG_TAG
#define EMB_BTN_LOG_TAG         "EMB_BTN"

/*============================ MACROFIED FUNCTIONS ===========================*/
/*============================ TYPES =========================================*/
/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/
/*============================ IMPLEMENTATION ================================*/

/*-------------------------------------------------*
 *                 Initialization                  *
 *-------------------------------------------------*/
bool emb_btn_init(emb_btn_msg_t *ptBuffer, uint32_t wCapacity)
{

}

emb_btn_cfg_t emb_btn_default_cfg(void)
{

}

bool emb_btn_register(emb_btn_t *ptThis, const emb_btn_cfg_t *ptCFG)
{

}

bool emb_btn_register_combo(emb_btn_combo_t     *ptThis,
                            const emb_btn_cfg_t *ptCFG,
                            emb_btn_t *const    *pptMembers,
                            uint8_t              chMemberCount)
{
    
}


/*-------------------------------------------------*
 *                   Processing                    *
 *-------------------------------------------------*/
void emb_btn_scan(void)
{

}

bool emb_btn_get_event(emb_btn_msg_t *ptMsg)
{

}


/*-------------------------------------------------*
 *                     Control                     *
 *-------------------------------------------------*/
void emb_btn_enable_event(emb_btn_t *ptThis, uint8_t chMask)
{

}

void emb_btn_disable_event(emb_btn_t *ptThis, uint8_t chMask)
{

}


/*-------------------------------------------------*
 *                     Status                      *
 *-------------------------------------------------*/
bool emb_btn_is_pressed(const emb_btn_t *ptThis)
{

}

bool emb_btn_is_holding(const emb_btn_t *ptThis)
{

}

/*============================ END ===========================================*/
