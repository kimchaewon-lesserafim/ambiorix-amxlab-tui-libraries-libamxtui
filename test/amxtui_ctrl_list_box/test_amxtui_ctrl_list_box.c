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
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>

#include <sys/ioctl.h>

#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxt/amxt_tty.h>

#include <amxtui/amxtui_screen.h>
#include <amxtui/amxtui_widget.h>
#include <amxtui/amxtui_controller.h>
#include <amxtui/ctrl/amxtui_ctrl_list_box.h>

#include "../../include_priv/amxtui_priv.h"
#include "../mocks/mocks.h"

#include "test_amxtui_ctrl_list_box.h"

amxtui_ctrl_t ctrl_screen;

void test_amxtui_ctrl_list_box_create(UNUSED void** state) {
    amxtui_widget_t* widget1 = NULL;
    amxtui_widget_t* widget2 = NULL;
    amxtui_ctrl_t* ctrl = NULL;

    set_terminal_size(80, 50);
    assert_int_equal(amxtui_screen_init(), 0);

    amxtui_widget_new(&widget1,
                      "list-box",
                      100, amxtui_percentage,
                      100, amxtui_percentage);
    amxtui_widget_new(&widget2,
                      NULL,
                      100, amxtui_percentage,
                      100, amxtui_percentage);

    assert_int_equal(amxtui_screen_add_widget(widget1), 0);
    assert_int_equal(amxtui_screen_add_widget(widget2), 0);
    amxtui_screen_redraw();

    ctrl = amxtui_widget_get_ctrl(widget1);
    assert_non_null(ctrl);
    amxtui_widget_set_ctrl(widget2, ctrl);
    assert_true(amxtui_ctrl_is_type(ctrl, "list-box"));

    assert_int_equal(amxtui_widget_delete(&widget1), 0);
    amxtui_screen_redraw();

    ctrl = amxtui_widget_get_ctrl(widget2);
    assert_non_null(ctrl);
    assert_true(amxtui_ctrl_is_type(ctrl, "list-box"));

    assert_int_equal(amxtui_widget_delete(&widget2), 0);

    assert_int_equal(amxtui_screen_cleanup(), 0);
}

void test_amxtui_ctrl_list_box_add_items(UNUSED void** state) {
    amxtui_widget_t* widget = NULL;
    amxtui_ctrl_t* ctrl = NULL;

    assert_int_equal(amxtui_screen_init(), 0);

    amxtui_widget_new(&widget,
                      "list-box",
                      100, amxtui_percentage,
                      100, amxtui_percentage);

    assert_int_equal(amxtui_screen_add_widget(widget), 0);
    ctrl = amxtui_widget_get_ctrl(widget);
    assert_non_null(ctrl);

    assert_int_equal(amxtui_ctrl_lb_add(ctrl, "Text 1"), 0);
    assert_int_equal(amxtui_ctrl_lb_add(ctrl, "Line 1"), 0);
    assert_int_equal(amxtui_ctrl_lb_add(ctrl, "Line 2"), 0);
    assert_int_equal(amxtui_ctrl_lb_add(ctrl, "Text 2"), 0);
    amxtui_screen_redraw();

    test_key_page_down();
    test_key_page_up();
    test_key_end();
    test_key_home();
    test_key_down();
    test_key_up();
    test_key_enter();
    test_key_left();
    test_key("a");
    test_key("L");

    assert_int_equal(amxtui_widget_delete(&widget), 0);
    assert_int_equal(amxtui_screen_cleanup(), 0);
}
