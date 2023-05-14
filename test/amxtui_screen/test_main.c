/****************************************************************************
**
** - DISCLAIMER OF WARRANTY -
**
** THIS FILE IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND, EITHER
** EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO, THE IMPLIED
** WARRANTIES OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR
** PURPOSE.
**
** THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE SOURCE
** CODE IS WITH YOU. SHOULD THE SOURCE CODE PROVE DEFECTIVE, YOU
** ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.
**
** - LIMITATION OF LIABILITY -
**
** IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN
** WRITING WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES
** AND/OR DISTRIBUTES THE SOURCE CODE, BE LIABLE TO YOU FOR DAMAGES,
** INCLUDING ANY GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES
** ARISING OUT OF THE USE OR INABILITY TO USE THE SOURCE CODE
** (INCLUDING BUT NOT LIMITED TO LOSS OF DATA OR DATA BEING RENDERED
** INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD PARTIES OR A FAILURE
** OF THE SOURCE CODE TO OPERATE WITH ANY OTHER PROGRAM), EVEN IF SUCH
** HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH
** DAMAGES.
**
****************************************************************************/

#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>
#include <cmocka.h>

#include "test_amxtui_screen.h"

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_amxtui_screen_init),
        cmocka_unit_test(test_amxtui_screen_handles_resize),
        cmocka_unit_test(test_amxtui_screen_can_redraw),
        cmocka_unit_test(test_amxtui_screen_can_add_widget),
        cmocka_unit_test(test_amxtui_screen_can_add_child_widgets),
        cmocka_unit_test(test_amxtui_screen_can_position_widget),
        cmocka_unit_test(test_amxtui_screen_can_set_focus),
        cmocka_unit_test(test_amxtui_screen_can_show_and_hide),
        cmocka_unit_test(test_amxtui_screen_can_read_input),
        cmocka_unit_test(test_amxtui_screen_can_show_message_box),
        cmocka_unit_test(test_amxtui_screen_can_set_screen_ctrl),
    };
    return cmocka_run_group_tests_name("amxtui-screen", tests, NULL, NULL);
}
