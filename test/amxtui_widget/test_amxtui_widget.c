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
#include <amxtui/ctrl/amxtui_ctrl_snake.h>

#include "../../include_priv/amxtui_priv.h"
#include "../mocks/mocks.h"

#include "test_amxtui_widget.h"

amxtui_ctrl_t ctrl_screen;

void test_amxtui_widget_create(UNUSED void** state) {
    amxtui_widget_t* widget = NULL;

    set_terminal_size(40, 50);
    assert_int_equal(amxtui_screen_init(), 0);

    amxtui_widget_new(&widget,
                      NULL,
                      100, amxtui_percentage,
                      100, amxtui_percentage);

    assert_int_equal(amxtui_screen_add_widget(widget), 0);
    amxtui_screen_redraw();

    assert_int_equal(amxtui_widget_delete(&widget), 0);
    assert_int_equal(amxtui_screen_cleanup(), 0);
}

void test_amxtui_widget_can_add_buttons(UNUSED void** state) {
    amxtui_widget_t* widget = NULL;

    assert_int_equal(amxtui_screen_init(), 0);

    amxtui_widget_new(&widget,
                      NULL,
                      100, amxtui_percentage,
                      100, amxtui_percentage);

    assert_int_equal(amxtui_widget_add_button(widget, "Button1"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button2"), 0);

    assert_int_equal(amxtui_screen_add_widget(widget), 0);
    amxtui_screen_set_focus(widget);

    amxtui_screen_redraw();

    assert_int_equal(amxtui_widget_delete(&widget), 0);
    assert_int_equal(amxtui_screen_cleanup(), 0);
}

void test_amxtui_widget_can_remove_buttons(UNUSED void** state) {
    amxtui_widget_t* widget = NULL;

    assert_int_equal(amxtui_screen_init(), 0);

    amxtui_widget_new(&widget,
                      NULL,
                      100, amxtui_percentage,
                      100, amxtui_percentage);

    assert_int_equal(amxtui_widget_add_button(widget, "Button1"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button2"), 0);

    assert_int_equal(amxtui_screen_add_widget(widget), 0);
    amxtui_screen_set_focus(widget);
    amxtui_screen_redraw();

    assert_int_equal(amxtui_widget_remove_button(widget, "Button1"), 0);
    assert_int_equal(amxtui_widget_remove_button(widget, "Button2"), 0);
    amxtui_screen_redraw();

    assert_int_equal(amxtui_widget_delete(&widget), 0);
    assert_int_equal(amxtui_screen_cleanup(), 0);
}

void test_amxtui_widget_can_select_button(UNUSED void** state) {
    amxtui_widget_t* widget = NULL;

    assert_int_equal(amxtui_screen_init(), 0);

    amxtui_widget_new(&widget,
                      NULL,
                      100, amxtui_percentage,
                      100, amxtui_percentage);

    assert_int_equal(amxtui_widget_add_button(widget, "Button1"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button2"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button3"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button4"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button5"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button7"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button8"), 0);
    assert_int_equal(amxtui_widget_add_button(widget, "Button9"), 0);

    assert_int_equal(amxtui_screen_add_widget(widget), 0);
    amxtui_screen_set_focus(widget);
    amxtui_screen_redraw();

    test_key_tab();
    amxtui_screen_redraw();

    test_key_right();
    amxtui_screen_redraw();

    test_key_left();
    amxtui_screen_redraw();

    test_key_right();
    amxtui_screen_redraw();
    test_key_enter();
    test_key_right();
    amxtui_screen_redraw();
    test_key_right();
    amxtui_screen_redraw();
    test_key_right();
    amxtui_screen_redraw();
    test_key_right();
    amxtui_screen_redraw();
    test_key_right();
    amxtui_screen_redraw();
    test_key_right();
    amxtui_screen_redraw();
    test_key_right();
    amxtui_screen_redraw();

    assert_int_equal(amxtui_widget_delete(&widget), 0);
    assert_int_equal(amxtui_screen_cleanup(), 0);
}
