/* 
 * The MIT License (MIT)
 *
 * Copyright (c) 2022 ave oezkal (ave.zone)
 * Copyright (c) 2019 Ha Thach (tinyusb.org)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "bsp/board.h"
#include "tusb.h"

#include "SwitchDescriptors.h"
//#include "input.h"

void input_task(void);

/*------------- MAIN -------------*/
int main(void)
{
    board_init();
    tusb_init();

    // prepare_input();
    board_led_write(true);

    while (1) {
        tud_task();

        input_task();
    }

    return 0;
}

//--------------------------------------------------------------------+
// USB HID
//--------------------------------------------------------------------+

static void send_hid_report(uint16_t buttons, uint8_t hat)
{
    // skip if hid is not ready yet
    if ( !tud_hid_ready() ) return;

    SwitchOutReport out_report =
    {
        .buttons = buttons,
        .hat = hat,
        .lx = SWITCH_JOYSTICK_MID,
        .ly = SWITCH_JOYSTICK_MID,
        .rx = SWITCH_JOYSTICK_MID,
        .ry = SWITCH_JOYSTICK_MID
    };

    tud_hid_report(0, &out_report, sizeof(out_report));
}

void input_task(void)
{
    // const uint32_t interval_ms = 25;
    const uint32_t interval_ms = 50;
    static uint32_t start_ms = 0;
    if ( !tud_hid_ready() ) return;

    if (board_millis() - start_ms < interval_ms) return; // not enough time
    start_ms = board_millis();

    static bool alt_input = false;
    static uint32_t input_instructions_progress = 0;
    static uint32_t input_instructions_steps = 0;

    uint16_t buttons = 0;
    uint8_t hat = SWITCH_HAT_NOTHING;
    if (!alt_input) {
        if (board_button_read()) {
            alt_input = true;
            input_instructions_progress = 0;
        }
    }


    uint8_t instruction = input_instructions_progress / 4;

    if (alt_input) {
        input_instructions_steps = 6;
        buttons |= ((instruction) == 1) ? SWITCH_MASK_PLUS : 0;
        buttons |= ((instruction) == 2) ? SWITCH_MASK_X : 0;
        buttons |= ((instruction) == 4 || (instruction) == 6) ? SWITCH_MASK_A : 0;

        if (instruction == 5) {
            hat = SWITCH_HAT_RIGHT;
        } else if (instruction == 3) {
            hat = SWITCH_HAT_DOWN;
        } else {
            hat = SWITCH_HAT_NOTHING;
        }
    } else {
        input_instructions_steps = 4;
        buttons |= ((instruction) == 1) ? SWITCH_MASK_PLUS : 0;
        buttons |= ((instruction) == 2) ? SWITCH_MASK_X : 0;
        buttons |= ((instruction) == 4) ? SWITCH_MASK_A : 0;

        if (instruction == 3) {
            hat = SWITCH_HAT_RIGHT;
        } else {
            hat = SWITCH_HAT_NOTHING;
        }
    }



    board_led_write(instruction & 1);

    send_hid_report(buttons, hat);
    input_instructions_progress++;
    if (input_instructions_progress == (input_instructions_steps+1)*4) {
        input_instructions_progress = 0;
    }
}

// Invoked when received GET_REPORT control request
// Application must fill buffer report's content and return its length.
// Return zero will cause the stack to STALL request
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen)
{
    return 0;
}


// Invoked when received SET_REPORT control request or
// received data on OUT endpoint ( Report ID = 0, Type = 0 )
void tud_hid_set_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize)
{
    return;
}
